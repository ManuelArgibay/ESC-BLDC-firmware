#ifndef ADC_H
#define ADC_H

#include <stdint.h>

// Potenciómetro (PE0 = AIN3)

extern volatile uint16_t adc_valor_antiguo;   // lectura anterior (para el limitador). La usa también initialRamp

void initADC(void);
uint32_t leerADC(void);

#endif
