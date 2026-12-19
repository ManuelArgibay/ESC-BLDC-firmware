#include "registros.h"
#include "timers.h"

volatile uint32_t contador = 0;
volatile uint32_t limite = 0;

// Inicialización del timer 0 -> Delays
void initTimer0(void)
{
	RCGCTIMER |= 0x00000001; // Habilito el reloj en el timer 0

	//Para poder proseguir, hay que asegurarnos que el timer esta armado (Ready) -> se lee PRTIMER
	while ((PRTIMER & 0x01) != 0x01);

	GPTMCTL0 &= ~(0x00000001); // Deshabilito el timer para configurarlo (requerimiento de fabricante)
	GPTMCFG0 &= 0xFFFFFFF8; // Timer de 32 bits
	GPTMTAMR0 = (GPTMTAMR0 & 0xFFFFFFFC) | 0x00000002; // Modo de timer periódico
	GPTMTAILR0 = 15999; // 16000 clocks a 16 MHz = 1 ms => delayMilis(milisegundos)
	GPTMIMR0 |= 0x00000001; // Habilito interrupciones
	NVIC_EN0 = (1 << 19); // Habilito la interrupción 19 (Timer 0A) en el NVIC
}

// Inicialización del timer 1 -> conmutación del BLDC (lazo abierto y lazo cerrado)
void initTimer1(void)
{
	RCGCTIMER |= 0x00000002; // Habilito el reloj en el timer 1

	//Para poder proseguir, hay que asegurarnos que el timer esta armado (Ready) -> se lee PRTIMER
	while ((PRTIMER & 0x02) != 0x02);

	GPTMCTL1 &= ~(0x00000001); // Deshabilito el timer para configurarlo (requerimiento de fabricante)
	GPTMCFG1 &= 0xFFFFFFF8; // Timer de 32 bits
	GPTMTAMR1 = (GPTMTAMR1 & 0xFFFFFFFC) | 0x00000002; // Modo de timer periódico
	GPTMTAILR1 = 0x000019C8; // solo valor inicial: 6600 clocks, es decir velocidad al 50% (suponiendo velocidad máxima de 200Hz, y como son 6 ciclos es 1200Hz, que serían unos 13200 clocks a 16MHz)
	GPTMIMR1 |= 0x00000001; // Habilito interrupciones
	NVIC_EN0 = (1 << 21); // Habilito la interrupción 21 (Timer 1A) en el NVIC
	GPTMCTL1 |= 0x00000001; // Habilito el timer
}

void setTimerLoad(uint32_t adc)
{
	// Como el valor de clocks tiene que ser inversamente proporcional al valor del ADC, establecemos la ecuación CLKS = K / ADC,
	// y para calcular el valor de K establecemos la condición que conocemos -> a velocidad máxima
	// A velocidad máxima (cuando el ADC vale 4095) el motor gira alrededor de 200Hz, por lo que los ciclos irían a 1200Hz
	// A partir de un clock de 16MHz, para tener una frecuencia de 1200Hz se necesita
	// K = ADC * CLKS = 16000000 * 4095 / 1200 = 54600000
	if(adc >= 4000)
	{
		adc = 4000;
	}
	else if(adc <= 850)
	{
		adc = 850; // El periodo de fase máximo que puede haber es de 4ms (250Hz)
	}

	uint32_t clocks = 54600000 / adc;
	GPTMTAILR1 = clocks;

}

// Recarga el Timer 1. Se usa para indicar cuando sera la proxima commutacion en closee loop.
// recibe directamente los clokcs, no valor de AD
void cargarTimer1(uint32_t clocks)
{
	GPTMTAILR1 = clocks;        // Nuevo valor: el contador se recarga con él en el siguiente ciclo
	GPTMICR1 = 0x00000001;      // Borro un posible timeout pendiente
	NVIC_UNPEND0 = (1 << 21);   // borra aviso controlador interrupciones
}

void delayMilis(uint32_t milisegundos){

	limite = milisegundos;
	contador = 0;

	GPTMCTL0 |= 0x00000001;

	while(contador < limite);

	GPTMCTL0 &= ~(0x00000001);

}

// INTERRUPCIÓN


//saltacada ms durante delayMillis
void Timer0AHandler (void){

	contador += 1;

	GPTMICR0 = 0x00000001;

}
