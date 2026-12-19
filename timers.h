#ifndef TIMERS_H
#define TIMERS_H

#include <stdint.h>

// Timer 0: delays de milisegundos
// Timer 1: conmutación del motor (su interrupción, Timer1AHandler, está en motor.c)

void initTimer0(void);
void initTimer1(void);
void delayMilis(uint32_t milisegundos);
void setTimerLoad(uint32_t adc);     // lazo abierto: velocidad a partir del ADC
void cargarTimer1(uint32_t clocks);  // lazo cerrado: próxima conmutación dentro de 'clocks' ciclos

#endif
