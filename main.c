#include <stdint.h>

/*

ESC sensorless para motor BLDC

Funcionamiento resumido (close-loop):
- Rampa de arranque: sirve para el arranque en lazo abiertoy poder vencer la fuerza de friccion del motor
- Comprobacion cruces por cero (sincronizando): se sigue en open-loop a velocidad fija mientras se comprueba que se detecten bien los pasos opor cero de la bemf
- Close-loop: una vez comprobado el correcto paso por cero la conmutación la marca la BEMF: se detecta el cruce. El potenciómetro controla el duty.
- fallo: en caso de que el motor no consiga entrar en close loop, se detiene

Archivos:
- config.h    parámetros
- registros.h direcciones de los registros y pines
- sistema.c   relojes y configuración de los pines
- timers.c    Timer 0 (delays) y Timer 1 (cuándo conmutar)
- pwm.c       configuracion PWM y el duty
- puente.c    highA/B/C, lowA/B/C, allOff
- adc.c       potenciómetro
- bemf.c      detección del cruce por cero (lazo cerrado)
- motor.c     estados, conmutación (Timer1AHandler) y rampa de arranque
- main.c      orden de inicialización y bucle principal

*/

#include "registros.h"
#include "config.h"
#include "sistema.h"
#include "timers.h"
#include "pwm.h"
#include "puente.h"
#include "adc.h"
#include "bemf.h"
#include "motor.h"


// MAIN

int main(void)
{

	// Se inicializa el sistema, GPIOs, PWM, ADC, Timers y, en caso de querer el transito a close-loop, se activa la vemf

	initSys();			//inicializacion del sistema
	initGPIOs();		//inicializacion de gpios
	initPWM();			//iniializacion pwm

#if HABILITAR_LAZO_CERRADO
	initBEMF();     // Solo en close loop: en open loop no se activa nada de la BEMF
#endif

	initADC();		// inicializacion el adc
	initTimer0();	//inicializacion del timer0
	initTimer1();	//inicializacion el timer1

	initialRamp();	//rampa de arranque

	// Tras la inicializacion, se entra en el bucle de funcionamiento
	//Hay tres modos: openloop, closeloop y fallo (motor parado)
	while(1)
	{
		if (estado == STATE_LAZO_CERRADO) //close loop. el poteniometro controla el duty (control tension bobinas: aumenta el par)
		{
			adc_valor = leerADC();	//leemos el valor de duty del potenciometro
			setPWMLoad(adc_valor);	//asignamos el nuevo duty al pwm
		}
		else if (estado == STATE_LAZO_ABIERTO) //openloop. el potenciometro controla la velocidad (duty fijo a 14%,que es el minimo que necesita el motor para vencer la friccion y estar en marcha )
		{
			adc_valor = leerADC();  //leemos el valor de velociad del potenciometro
			setPWMLoad(DUTY_MIN);	//se asigna el duty con el que se trabajara (14$)
		}	
		else if (estado == STATE_FALLO) // Motor parado.reset placa para volver a arrancar
		{
			allOff(); //apaga los mosfets de las 3 fases tanto highside como lowside
		}
		delayMilis(100); // el bucle se repite cada 100ms
	}

	return 0;
}
