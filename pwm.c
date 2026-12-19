#include "registros.h"
#include "config.h"
#include "pwm.h"

// Escribe el duty (en %) en los 3 generadores en vez de en valores de ADC.
void escribirDuty(uint32_t duty)
{
	uint32_t comparador = PWM_LOAD - PWM_LOAD * duty / 100; // Este es el valor del comparador
	PWM0CMPA = (PWM0CMPA & 0xFFFF0000) | comparador; // duty en PB7
	PWM1CMPA = (PWM1CMPA & 0xFFFF0000) | comparador; // duty en PB5
	PWM2CMPA = (PWM2CMPA & 0xFFFF0000) | comparador; // duty en PE4

	

	uint32_t muestreo; // Instante en el que se muestrear la BEMF

	// Justo después de cada flanco del PWM la BEMF tiene picos de ruido, así que se
	// muestrea lo más lejos posible de los flancos para que no interfiera:
	if (duty >= 50) //el trozo largo del duty es el de nivel alto (el contadorva de de 499 a comparador)
	{
		muestreo = (PWM_LOAD + comparador) / 2; //mitad del trozo alto
	}
	else // el trozo largo es el de nivel BAJO (el contador va de 'comparador' a 0)
	{
		muestreo = comparador / 2; //mitad del trozo bajo
	}
	if (muestreo < 1)
	{
		muestreo = 1;  // nunca se debe muestrear a 0: ahí el contador vuelve a 499 y hay un flanco
	}
	PWM0CMPB = (PWM0CMPB & 0xFFFF0000) | muestreo; //cuando el contador llega a muestreo, salta la interrupcion quepermite leer la bemf (PWM0Gen0Handler)
}

void initPWM(void)
{

	//PWM0 -> PB7(PWM0 GENB)
	PWM0CTL &= 0xFFFFFFFD; // Modo Count-Down
	PWM0GENB |= 0x0000008C; //PWM1 utiliza el generador B
	PWM0LOAD = (PWM0LOAD & 0xFFFF0000) | PWM_LOAD; // Definido un LOAD de 499 para un PWM de 32kHz -> 16MHz / 32kHz - 1 = 499
	PWM0CTL |= 0x00000001;  // Comienza a funcionar el PWM0

	// PWM1 PB5(PWM1 GENB)
	PWM1CTL &= 0xFFFFFFFD; // Modo Count-Down
	PWM1GENB |= 0x0000008C; //PWM3 utiliza el generador B
	PWM1LOAD = (PWM1LOAD & 0xFFFF0000) | PWM_LOAD; // Definido un LOAD de 499 para un PWM de 32kHz -> 16MHz / 32kHz - 1 = 499
	PWM1CTL |= 0x00000001;  // Comienza a funcionar el PWM1

	// PWM2 -> PE4(PWM2 GENA)
	PWM2CTL &= 0xFFFFFFFD; // Modo Count-Down
	PWM2GENA |= 0x0000008C; //PWM4 utiliza el generador A
	PWM2LOAD = (PWM2LOAD & 0xFFFF0000) | PWM_LOAD; // Definido un LOAD de 499 para un PWM de 32kHz -> 16MHz / 32kHz - 1 = 499
	PWM2CTL |= 0x00000001;  // Comienza a funcionar el PWM2

	// Duty inicial conocido. Sin esto CMPA = 0 y el duty sería casi del 100 % hasta que se configure
	escribirDuty(18);
}

void setPWMLoad(uint32_t adc)
{

	if (adc >= 4000)
	{
		adc = 4000; // Damos un poco de rango para no llegar a duty de 100% y descargar capacidad de bootstrap (duty_max ≈ 98%)
	} else if(adc <= DUTY_MIN)
	{
		adc = DUTY_MIN;  // El duty mínimo que puede tener el motor es de alrededor del 14% (mínimo para vencer la fricción del motor con este en movimiento)
	}

	uint32_t duty = (adc * 100) >> 12; // Multiplico el adc por 100 para pasarlo a porcentaje y luego lo desplazo 12 posiciones (ADCMAX = 4096 = 2^12)

	if(duty != 0)
	{
		escribirDuty(duty);
	}

}

void setFirstPWMLoad(uint32_t duty){

	escribirDuty(duty);

}
