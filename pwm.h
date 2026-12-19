#ifndef PWM_H
#define PWM_H

#include <stdint.h>

// Los 3 generadores PWM (uno por fase) y el duty

void initPWM(void);
void escribirDuty(uint32_t duty);      // duty en % (no en valores del ADC)
void setPWMLoad(uint32_t adc);         // duty a partir del ADC (potenciómetro)
void setFirstPWMLoad(uint32_t duty);   // duty fijo en % (rampa)

#endif
