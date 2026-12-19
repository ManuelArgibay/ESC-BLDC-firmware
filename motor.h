#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

// Estados del motor, conmutación (Timer 1) y rampa de arranque

#define STATE_RAMPA         0   //estado rampa de arranque
#define STATE_SINCRONIZANDO 1    //regimen previo al close loop que permite que detecten bien los pasos porcero
#define STATE_LAZO_CERRADO  2   // regimen close loop
#define STATE_LAZO_ABIERTO  3  // para funcionar en lazo abierto. solo hay que habilitarlo si HABILITAR_LAZO_CERRADO = 0
#define STATE_FALLO         4  // detiene limpiamente el motor si no se sincroniza o nose entra en close loop

extern volatile uint8_t estado;
extern volatile uint16_t adc_valor;

void pararMotor(void);
void initialRamp(void);

#endif
