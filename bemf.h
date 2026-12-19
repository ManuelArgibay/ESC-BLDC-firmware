#ifndef BEMF_H
#define BEMF_H

#include <stdint.h>

// Detección de la BEMF (cruce por cero) para el lazo cerrado.
// Estas variables las usan también Timer1AHandler e initialRamp (motor.c)

extern volatile uint8_t  pin_bemf;            
extern volatile uint8_t  valor_tras_cruce;    
extern volatile uint32_t muestras_ignorar;    
extern volatile uint8_t  armado;              
extern volatile uint8_t  coincidencias;       
extern volatile uint8_t  cruce_en_este_paso;  
extern volatile uint32_t cruces_seguidos;     
extern volatile uint32_t periodo_medio;       
extern volatile uint32_t fallos;             

void initBEMF(void);

#endif
