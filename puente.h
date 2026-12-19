#ifndef PUENTE_H
#define PUENTE_H

// Puente de 3 inversores: qué fase va al PWM (high) y cuál a masa (low)

void highA(void);
void highB(void);
void highC(void);
void lowA(void);
void lowB(void);
void lowC(void);
void allOff(void);

#endif
