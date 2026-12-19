#ifndef REGISTROS_H
#define REGISTROS_H

#include <stdint.h>

// CONFIGURACION REGISTROS

//System definitions
#define SYSCTL_RCGCGPIO *((volatile uint32_t *) 0x400FE608) //permite activar /desactivar los modulos GPIO del Run mode
#define SYSCTL_PRGPIO *((volatile uint32_t *) 0x400FEA08) //indica cuando los modulos estaran listos para ser accedidos por el SW
#define SYSCTL_RCC *((volatile uint32_t *) 0x400FE060) //este registro controla el clock cuando estamos en run mode
#define SYSCTL_RCGCPWM *((volatile uint32_t *) 0x400FE640) //registro para activar el clock control para los puertos que tendran PWM
#define SYSCTL_PRPWM *((volatile uint32_t *) 0x400FEA40)  //este registro indica cuando los puertos estaran listos para ser configurados como PWM
#define NVIC_EN0 *((volatile uint32_t *) 0xE000E100)  // habilita interrupciones 0-31 en el NVIC (controlador de interrupciones)
#define NVIC_UNPEND0 *((volatile uint32_t *) 0xE000E280)  // borra interrupciones pendientes 0-31 en el NVIC

// SysTick: segun el datasheet del fabricante, es el contador optimo para medir cuanto tarda algo en completarse y cuanto tiempo ha pasado (justo lo del tiempo entre cruces por 0)
// contador de 24 bits a 16 MHz (cuenta hacia abajo).
#define NVIC_ST_CTRL    (*((volatile uint32_t *) 0xE000E010)) //se habilita el Systick y se elige el reloj a usar
#define NVIC_ST_RELOAD  (*((volatile uint32_t *) 0xE000E014)) //valor desde el que reinicia la cuenta al llegar a 0 (es step-down)
#define NVIC_ST_CURRENT (*((volatile uint32_t *) 0xE000E018)) //valor acual del contador

// PUERTOS

//Port B
#define GPIOB_DIR *((volatile uint32_t *) 0x40005400)   //dirección pines (Puerto B)
#define GPIOB_DATA *((volatile uint32_t *) 0x400053FC)  //registro de datos (Puerto B). Offset 0x3FC: con 0x000 la máscara de dirección es 0 y no se accede a ningún bit
#define GPIOB_AFSEL *((volatile uint32_t *) 0x40005420) //selección de función alternativa (Puerto B)
#define GPIOB_DEN  *((volatile uint32_t *) 0x4000551C) //registro de digital Enable (Puerto B)
#define GPIOB_AMSEL *((volatile uint32_t *) 0x40005528) //registro función analógica (Puerto B)
#define GPIOB_PCTL *((volatile uint32_t *) 0x4000552C)  //registro para seleccionar función PWM (Puerto B)

//Port D
#define GPIOD_DIR *((volatile uint32_t *) 0x40007400)   //dirección pines (Puerto D)
#define GPIOD_DATA *((volatile uint32_t *) 0x400073FC)  //registro de datos (Puerto D). Offset 0x3FC: con 0x000 la máscara de dirección es 0 y no se accede a ningún bit
#define GPIOD_AFSEL *((volatile uint32_t *) 0x40007420) //selección de función alternativa (Puerto D)
#define GPIOD_DEN   *((volatile uint32_t *) 0x4000751C) //registro de digital Enable (Puerto D)
#define GPIOD_AMSEL *((volatile uint32_t *) 0x40007528) //registro función analógica (Puerto D)
#define GPIOD_PCTL *((volatile uint32_t *) 0x4000752C)  //registro para seleccionar función PWM (Puerto D)

//Port E
#define GPIOE_DIR *((volatile uint32_t *) 0x40024400)   //dirección pines (Puerto E)
#define GPIOE_DATA *((volatile uint32_t *) 0x400243FC)  //registro de datos (Puerto E). Offset 0x3FC: con 0x000 la máscara de dirección es 0 y no se accede a ningún bit
#define GPIOE_AFSEL *((volatile uint32_t *) 0x40024420) //selección de función alternativa (Puerto E)
#define GPIOE_DEN   *((volatile uint32_t *) 0x4002451C) //registro de digital Enable (Puerto E)
#define GPIOE_AMSEL *((volatile uint32_t *) 0x40024528) //registro función analógica (Puerto E)
#define GPIOE_PCTL *((volatile uint32_t *) 0x4002452C)  //registro para seleccionar función PWM (Puerto E)

//Port F
#define GPIOF_DIR *((volatile uint32_t *) 0x40025400)   //dirección pines (Puerto F)
#define GPIOF_DATA *((volatile uint32_t *) 0x400253FC)  //registro de datos (Puerto F). Offset 0x3FC: con 0x000 la máscara de dirección es 0 y no se accede a ningún bit
#define GPIOF_DATA_PF3 *((volatile uint32_t *) 0x40025020) // Solo lee/escribe PF3 (LED verde de la LaunchPad), así no toca PF2 (low-side de la fase C)
#define GPIOF_AFSEL *((volatile uint32_t *) 0x40025420) //selección de función alternativa (Puerto F)
#define GPIOF_DEN   *((volatile uint32_t *) 0x4002551C) //registro de digital Enable (Puerto F)
#define GPIOF_AMSEL *((volatile uint32_t *) 0x40025528) //registro función analógica (Puerto F)
#define GPIOF_PCTL *((volatile uint32_t *) 0x4002552C)  //registro para seleccionar función PWM (Puerto F)


// PWM

#define PWMSYNC   *((volatile uint32_t *) 0x40028004)  //permite sincronizar los pwm de las 3 fases, poniendolos a todos a 0 (asi todos contaran a la vez)
#define PWMENABLE *((volatile uint32_t *) 0x40028008) //permite encender / apagar PMWM
#define PWMINTEN  *((volatile uint32_t *) 0x40028014)  // permite pasar la interrupcion de cada generador al NVIC

// PWM0 -> PB7 (M0PWM1). Es el generador que se utilizara para leer la BEMF. Como los tres PWM estaran sincronizadas (PWMSYNC), leer un generador equivale a leer a los 3.
#define PWM0CTL *((volatile uint32_t *) 0x40028040)    // generador funcionando y step-don
#define PWM0INTEN *((volatile uint32_t *) 0x40028044)  // qué eventos del generador 0 generan interrupción. Exclusivo lectura BEMF
#define PWM0ISC *((volatile uint32_t *) 0x4002804C)    // borra las interrupciones del generador 0. Exclusivo lectura BEMF
#define PWM0LOAD *((volatile uint32_t *) 0x40028050)   //valor desde el que se empieza a contar (499)
#define PWM0CMPA *((volatile uint32_t*) 0x40028058)    //fija el duty
#define PWM0CMPB *((volatile uint32_t*) 0x4002805C)    //marca el momento en el que selee la BEMF
#define PWM0GENB *((volatile uint32_t*) 0x40028064)    //como se comporta la salida el contaor (en estado de LOAD, la salida vale 1, al llegar a CMPA, a 0)

// PWM1 -> PB5 (M0PWM3)
#define PWM1CTL *((volatile uint32_t *) 0x40028080)
#define PWM1LOAD *((volatile uint32_t *) 0x40028090)
#define PWM1GENB *((volatile uint32_t*) 0x400280A4)
#define PWM1CMPA *((volatile uint32_t*) 0x40028098)

// PWM2 -> PE4 (M0PWM4)
#define PWM2CTL *((volatile uint32_t *) 0x400280C0)
#define PWM2LOAD *((volatile uint32_t *) 0x400280D0)
#define PWM2GENA *((volatile uint32_t*) 0x400280E0)
#define PWM2CMPA *((volatile uint32_t*) 0x400280D8)


//ADC

// ADC init
#define PE0 0x01 //ADC
#define SYSCTL_RCGCADC *(volatile uint32_t*) 0x400FE638  // Enable/disable ADC modules from Run Mode
#define SYSCTL_PRADC *(volatile uint32_t*)   0x400FEA38  // Indica cuando los modulos ADC estan ready para ser leidos por el software
#define ADC0_ACTSS   *(volatile uint32_t*)   0x40038000
#define ADC0_EMUX    *(volatile uint32_t*)    0x40038014
#define ADC0_SSMUX3  *(volatile uint32_t*)    0x400380A0
#define ADC0_SSCTL3  *(volatile uint32_t*)    0x400380A4
#define ADC0_ISC     *(volatile uint32_t*)    0x4003800C //limpia (clear) las instrucciones pendientes

//ADC conversion
#define ADC0_PSSI    (*(volatile uint32_t *)0x40038028)  //inicio de conversion
#define ADC0_RIS     (*(volatile uint32_t *)0x40038004)  //interrupt status. sirve para indicar cuando ha finalizado la conversión
#define ADC0_SSFIFO3 (*(volatile uint32_t *)0x400380A8)  //guarda el resultado de la conversion


// TIMERS

#define RCGCTIMER *((volatile uint32_t *) 0x400FE604) //activa el reloj de los timers
#define PRTIMER *((volatile uint32_t *) 0x400FEA04) //indica cuándo los timers están listos

// Timer 0A
#define GPTMCFG0 (*(volatile uint32_t *)0x40030000)
#define GPTMTAMR0 (*(volatile uint32_t *)0x40030004)
#define GPTMCTL0 (*(volatile uint32_t *)0x4003000C)
#define GPTMIMR0 (*(volatile uint32_t *)0x40030018)
#define GPTMRIS0 (*(volatile uint32_t *)0x4003001C)
#define GPTMICR0 (*(volatile uint32_t *)0x40030024)
#define GPTMTAILR0 (*(volatile uint32_t *)0x40030028)

// Timer 1A
#define GPTMCFG1 (*(volatile uint32_t *)0x40031000)
#define GPTMTAMR1 (*(volatile uint32_t *)0x40031004)
#define GPTMCTL1 (*(volatile uint32_t *)0x4003100C)
#define GPTMIMR1 (*(volatile uint32_t *)0x40031018)
#define GPTMRIS1 (*(volatile uint32_t *)0x4003101C)
#define GPTMICR1 (*(volatile uint32_t *)0x40031024)
#define GPTMTAILR1 (*(volatile uint32_t *)0x40031028)


// definimos los pines que mas usaremos
#define PB5 0x20 //High Phase A
#define PE4 0x10 //High Phase B
#define PB7 0x80 //High Phase C

#define PD0 0x01 //Low Phase A
#define PB3 0x08 //Low Phase B
#define PF2 0x04 //Low Phase C

#define PD2 0x04 //BEMF Phase B
#define PD3 0x08 //BEMF Phase A
#define PD6 0x40 //BEMF Phase C

#define PF3 0x08 //LED verde de la LaunchPad. Se iluminara cada vez que haya un paso por cero

#endif
