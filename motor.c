#include "registros.h"
#include "config.h"
#include "puente.h"
#include "pwm.h"
#include "timers.h"
#include "adc.h"
#include "bemf.h"
#include "motor.h"

volatile uint8_t estado = STATE_RAMPA;
volatile uint8_t indice_fase = 0;
volatile uint16_t adc_valor = 0;


// Para el motor y deja el sistema en FALLO
void pararMotor(void)
{
	estado = STATE_FALLO;      // Primero el estado: así ninguna interrupción vuelve a encender nada
	GPTMCTL1 &= ~(0x00000001);  // Paro la conmutación
	allOff();
}

// Arranque en lazo abierto. Al terminar, intenta sincronizarse con la BEMF
void initialRamp(void){

	uint32_t initial_duty = 18;
	uint32_t final_duty = 14;
	uint32_t rampa_adc_timer;
	uint8_t i;

	estado = STATE_RAMPA;

	setFirstPWMLoad(initial_duty);

	for(i = 0; i<8; i++){

		rampa_adc_timer = 850 + (i * 292);

		setTimerLoad(rampa_adc_timer);

		delayMilis(500);

	}

	setFirstPWMLoad(final_duty);

#if HABILITAR_LAZO_CERRADO
	// Seguimos en lazo abierto a la velocidad final de la rampa mientras se comprueba que se detectan bien los cruces por cero

	periodo_medio = GPTMTAILR1; //valor que tarda el timer 1 en commutar. es lo que dura el paso al finalizar la rampa
	cruces_seguidos = 0;      
	cruce_en_este_paso = 1;  // es muy probable que el primer paso este a mediase s por eso que se ignora el paso actual y la busqueda del cruce por cero empieza en el siguiente paso
	estado = STATE_SINCRONIZANDO;

	// La interrupción del PWM pasa a LAZO_CERRADO cuando hay suficientes cruces seguidos (ver fichero bemf.c).
	// Si en 2 segundos no lo consigue, se para el motor.
	//si funciona correctamente, el loop se errara en unos 42ms (36 pasos x 1.18ms por paso), por loque hay 47 intentos para cerrar el bucle
	uint32_t t;
	for (t = 0; t < 20 && estado == STATE_SINCRONIZANDO; t++)
	{
		delayMilis(100);
	}

	if (estado == STATE_SINCRONIZANDO)
	{
		pararMotor(); // No se ha conseguido detectar la BEMF
	}

#else
	estado = STATE_LAZO_ABIERTO;
#endif

}


// INTERRUPCIÓN

// Timer 1: CONMUTACIÓN
//   - En lazo abierto salta a intervalos fijos (los marca la rampa o el potenciómetro). En ese caso hace exactamente lo mismo que el código original de open loop.
//   - En lazo cerrado lo programa cruceDetectado() para saltar 30° después de cada cruce
void Timer1AHandler (void){

	// si hay un fallo,se apagan los motores.
	if (estado == STATE_FALLO)
	{
		allOff();	//se apagan los motores
		GPTMICR1 = 0x00000001;	// se borra el aviso del timer para eviatar que la interrupcion vuelva a saltar
		return;
	}

	// en open-loop, el potenciometro controla cuando commuta el timer, lo que permite establecer un control de velocidad
	if (estado == STATE_LAZO_ABIERTO) 
	{
		setTimerLoad(adc_valor);	//control del timer
	}

	// tanto en sincronizando, como en el close-loop, se debe comprobar si ha habido cruce por cero
	if (estado == STATE_SINCRONIZANDO || estado == STATE_LAZO_CERRADO)
	{
		if (!cruce_en_este_paso)	//si no ha habido cruce
		{
			cruces_seguidos = 0;	//se pone a 0 elmarcador de cruces consecutivas

			if (estado == STATE_LAZO_CERRADO)
			{
				// Hemos llegado aquí por la conmutación de emergencia: no ha habido cruce
				fallos++;
				if (fallos >= 6) // 6 pasos seguidos sin cruce (una vuelta eléctrica): se determina el motor como perdido
				{
					pararMotor();
					GPTMICR1 = 0x00000001;	//se borra el aviso del timer
					return;
				}
			}
		}
		else
		{
			fallos = 0; //todo ok, sin fallos.
		}
	}

	// Secuencia de 6 pasos (igual que en el open loop original).
	// En cada paso se apunta además qué pin de BEMF hay que mirar (el de la fase al aire,
	// la que no está ni en high ni en low) y qué valor tendrá tras el cruce por cero:
	// 0 si la BEMF baja (en el paso siguiente esa fase va a masa), 1 si sube (va al PWM)
	switch (indice_fase)
	{
		case 0:
			highA();
			lowB();
			pin_bemf = PD6;         // Fase al aire: C
			valor_tras_cruce = 0;   // La BEMF de C baja
			indice_fase += 1;
			break;

		case 1:
			highA();
			lowC();
			pin_bemf = PD2;         // Fase al aire: B
			valor_tras_cruce = 1;   // La BEMF de B sube
			indice_fase += 1;
			break;

		case 2:
			highB();
			lowC();
			pin_bemf = PD3;         // Fase al aire: A
			valor_tras_cruce = 0;   // La BEMF de A baja
			indice_fase += 1;
			break;

		case 3:
			highB();
			lowA();
			pin_bemf = PD6;         // Fase al aire: C
			valor_tras_cruce = 1;   // La BEMF de C sube
			indice_fase += 1;
			break;

		case 4:
			highC();
			lowA();
			pin_bemf = PD2;         // Fase al aire: B
			valor_tras_cruce = 0;   // La BEMF de B baja
			indice_fase += 1;
			break;

		case 5:
			highC();
			lowB();
			pin_bemf = PD3;         // Fase al aire: A
			valor_tras_cruce = 1;   // La BEMF de A sube
			indice_fase = 0;
			break;

		default:
			highC();
			lowB();
			pin_bemf = PD3;
			valor_tras_cruce = 1;
			indice_fase = 0;
			break;
	}

	// tanto para el estado de sincronizacion como de lazo cerrado,
	// se prepara la busqueda del cruce por cero
	if (estado == STATE_SINCRONIZANDO || estado == STATE_LAZO_CERRADO)
	{
		uint32_t periodo_paso = 0;
		
		if (estado == STATE_LAZO_CERRADO) 
		{
			periodo_paso = periodo_medio; //la duracion media del paso se determina con la bemf
		}
		else {
			periodo_paso = GPTMTAILR1; //en el estado de sincronziacion, se determina el tiempo de paso con lo que tarda en commutar el timer el open loop
		} 

		muestras_ignorar = periodo_paso / (IGNORAR_BEMF * (PWM_LOAD + 1)); // se ignoran las muestras ocurridas durante los primeros 15 grados del paso. 
		armado = 0;
		coincidencias = 0;		//kas cuentes de "desoes de cruce" empiezan en cero
		cruce_en_este_paso = 0; //aun no se ha encontrado el cruce

		if (estado == STATE_LAZO_CERRADO)
		{
			// si el cruce no llega, se conmuta igualmente dentro de 2 pasos  y lo cuenta como fallo
			cargarTimer1(2 * periodo_medio);
		}
	}

	GPTMICR1 = 0x00000001; //como ya se ha atendido la interrupcion, se borra el aviso del timer

}
