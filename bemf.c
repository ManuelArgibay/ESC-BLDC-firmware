#include "registros.h"
#include "config.h"
#include "timers.h"
#include "motor.h"
#include "bemf.h"

// Detección de la BEMF
volatile uint8_t  pin_bemf = 0;                // es el pin en el que lee la bemf, el cual corresponde al que esta en el aire en el paso. Se activa por parte del Timer1AHandler
volatile uint8_t  valor_tras_cruce = 0;        // valor que tendrá pin_bemf tras el cruce por cero. Lo asigna el Timer1AHandler.
volatile uint32_t muestras_ignorar = 0;        // muestras que faltan que se ignoran en los primeros 15 grados tras la commutaion, para que la desmagnetización no dé un cruce falso
volatile uint8_t  armado = 0;                  // 0 = aún no se ha visto pin_bemf como estaba antes del cruce; 1 = ya se ha visto, ahora se espera el cruce por cero
volatile uint8_t  coincidencias = 0;           // lecturas seguidas de pin_bemf iguales a valor_tras_cruce
volatile uint8_t  cruce_en_este_paso = 0;      // 1 = ya se ha detectado el cruce de este paso. No se buscara el cruce hasta la siguiente commutacion.
volatile uint32_t cruces_seguidos = 0;         // pasos seguidos en los que se ha encontrado el cruce.
volatile uint32_t periodo_medio = 0;           // duración media del paso (60 grados electricos)
volatile uint32_t fallos = 0;                  // pasos seguidos sin cruce por cero en close loop. Si hay una vuelta electrica (6 pasos) sin deteccion, el motor se parara.

volatile uint32_t instante_cruce_anterior = 0; // valor del SysTick en el cruce anterior (para medir cuánto dura un paso)


// Inicialización de la detección de BEMF:
void initBEMF(void)
{
	// Los tres generadores cuentan a la vez, asi solo hay que muestrear el generador 0
	PWMSYNC = 0x00000007;

    //Se usa el SysTick para la gestión temporal de los cruces por cero
	NVIC_ST_CTRL = 0;              // Paro el SysTick para configurarlo
	NVIC_ST_RELOAD = 0x00FFFFFF;    // Cuenta máxima (24 bits) (aprox 1 segundo). 1 paso dura como mucho unos 4 ms, asi que sobra
	NVIC_ST_CURRENT = 0;            // Cualquier escritura pone el contador a 0.De esta forma se inicia desde un valor conocido
	NVIC_ST_CTRL = 0x00000005;      // ENABLE = 1, CLK_SRC = reloj del sistema (16 MHz).


	// interrupcion lectura BEMF
	PWM0ISC = 0x0000003F;           // Borro interrupciones pendientes.
	PWM0INTEN = 0x00000020;         // Interrupción cuando el contador pasa por CMPB bajando (INTCMPBD). Se usa count-own ya que el contador es del tipo step-down.
	PWMINTEN |= 0x00000001;         // El generador 0 puede interrumpir al controlador de interrupciones (NVIC)
	NVIC_EN0 = (1 << 10);           // Habilito la interrupción (PWM0 Generador 0) en el NVIC
}

// Se llama desde PWM0Gen0Handler cuando se confirma un cruce por cero
// Determina la duracion el paso y gestiona parte del close lop. La commutacion se realiza a los 30 grados electricos
// Al ser una funcion que solo se llama dentro de este archivo, se la define como static
static void cruceDetectado(void)
{
	uint32_t ahora = NVIC_ST_CURRENT; //tiempo que marca nuestro cronometro (SysTrick)
	uint32_t periodo = (instante_cruce_anterior - ahora) & 0x00FFFFFF; // La resta es asi ya que el SysTic es count-down. Para evitar overflow, se pone la mascara  0x00FFFFFF
	uint8_t periodo_valido = (cruces_seguidos > 0); // si en el anterior paso no se detecte cruce por cero, el periodo no es valido (ya que no se podria determinar)

	// Un cruce que llega demasiado pronto (antes de los 30 grados electricos) o demasiado tarde (120 grados) se ignora. El motor no cambia tan rapido de velocidad.
	if (periodo_valido && (periodo < periodo_medio / 2 || periodo > periodo_medio * 2))
	{
		armado = 0;			// no se cuenta como cruce
		coincidencias = 0; //se pone a 0 el contador de cruces
		return;
	}

	instante_cruce_anterior = ahora; //Se guarda el instante de este cruce para poder medir el periodo del siguiente paso
	cruce_en_este_paso = 1;		//se determina que hay cruce
	cruces_seguidos++;	//se incrementa el contaor de cruces
	GPIOF_DATA_PF3 ^= PF3; // El led verde de la Launchpad cambia de estado: comprobador visual de cruce

	// Solo si el paso anterior tambien tuvo cruce (y por tanto, se puede determinar el periodo)
	if (periodo_valido)
	{

		// media del paso: 3/4 la anterior + 1/4 la medida nueva
		//no se usa solo la ultima medida. Si esta es extraña, moveria toda la media. De esta forma solo la mueve un poco. Sirve para eliminar posible ruido
		//Ejemplo: media de 15.000 clocks. Llega una extraña de 5000 clocks. Si solo se usa la ultima muestra, el resultado es e 5000 clocks. 
		// Si se usa el filtro implementado, la nueva media sera de 12500 clocks
		periodo_medio = (3 * periodo_medio + periodo) / 4; 

		//Por ultimo, solo se cierra el lazo si s esta en el estado de sincronizacion y se han detectado el minimo de vueltas electricas definido.
		if (estado == STATE_SINCRONIZANDO && cruces_seguidos >= MIN_VUELTAS_ELECTRICAS)
		{
			fallos = 0;			//se reinicia el contador de fallos ya que solo suma en lazo cerrado
			estado = STATE_LAZO_CERRADO; // Se cierra el lazo
		}
	}

	if (estado == STATE_LAZO_CERRADO)
	{
		// Periodo para calcular el retardo: media entre el último medido y el filtrado.
		// El filtrado solo va con retraso cuando el motor acelera; así se sigue mejor
		uint32_t base = periodo_valido ? (periodo + periodo_medio) / 2 : periodo_medio;

		// Conmutación 30° después del cruce (medio paso)
		int32_t retardo = (int32_t)(base / 2);
		if (retardo < RETARDO_MINIMO_CLKS)
		{
			retardo = RETARDO_MINIMO_CLKS;
		}
		cargarTimer1((uint32_t)retardo);
	}
}


// INTERRUPCIÓN

// Esta interrupcion se encarga de buscar el cruce. Salta una vez por cada periodo de PWM (32 kHz).
// Si se detecta el cruce, mide el paso para evaluar si se trata de un error por ruido. 
// Finalmente, se programa la commutacion a 30 grados electricos para que sea centrada.
void PWM0Gen0Handler (void){

	PWM0ISC = 0x00000020; // Borro los avisos que pudieran haber por interrupcion

	// Solo se busca la BEMF si se esta en estado sincronizado o lazo cerrado
	// no se evalua solo si esta en el STATE_RAMPA ya que tampoco se mira la BEMF en FALLO
	if (estado != STATE_SINCRONIZANDO && estado != STATE_LAZO_CERRADO)
	{
		return; 
	}

	// Si ya se ha obtenido una deteccion de cruce por cero en este paso, no se busca la bemf, ya que interesa un cruce por paso
	if (cruce_en_este_paso)
	{
		return; 
	}

	// Evalua si quedan muestras de cruce por cero a ignorar (errores por desmagnetizacion,... en los primeros 15 grados electricos)
	if (muestras_ignorar > 0)
	{
		muestras_ignorar--; // Justo después de conmutar la fase al aire tiene picos, por lo que se ignora.
		return;
	}

	uint8_t lectura = 0; // lee el pin de la bemf

	// se lee solo el pin del puerto D que corresponde a la fase al aire (pin_bemf)
	if (GPIOD_DATA & pin_bemf)
	{
		lectura = 1;  //la fase se encuentra por encima el nodo neutro (con el que se compara en el comparador)
	} else {
		lectura = 0; //la fase se encuentra por debajo el nodo neutro 
	}

	// Antes de aceptar un cruce hay que ver el valor que habia antes del cruce, asi no se confunde el final de la desmagnetización con un cruce falso
	if (!armado)
	{

		if (lectura != valor_tras_cruce) //si el pin tiene el valor de antes del cruce
		{
			armado = 1;	//a partir de la proxima muestra se busca el cruce
		}
		return;
	}

	if (lectura == valor_tras_cruce) //si el pin tiene el valor de despues del cruce
	{
		coincidencias++; //Varias muestras seguidas
		if (coincidencias >= FILTRO_RUIDO_BEMF) //si se supera el umbral determinado como ruido, se considera que se ha detectado un crue
		{
			cruceDetectado();
		}
	}
	else //no era un cruce, se estaba detectando ruido
	{
		coincidencias = 0; //el contador de muestras se reinicia ya que no era un cruce
	}

}
