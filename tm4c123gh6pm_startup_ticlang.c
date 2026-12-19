/******************************************************************************
 * tm4c123gh6pm_startup_ticlang.c - Startup para TM4C123GH6PM (TI Arm Clang)
 *
 * Contiene la tabla de vectores que el Cortex-M4 lee al arrancar:
 *   posición 0 -> valor inicial del stack pointer
 *   posición 1 -> dirección de la rutina de reset
 *   resto      -> rutinas de excepción e interrupciones
 *****************************************************************************/
#include <stdint.h>

void ResetISR(void);
static void NmiSR(void);
static void FaultISR(void);
static void IntDefaultHandler(void);

extern void _c_int00(void);     /* inicialización de C de TI: prepara variables y llama a main() */
extern uint32_t __STACK_END;    /* fin del stack, lo define el linker */

// Se hace un extern para que se pueda utilizar esta función dentro del main.c
extern void Timer0AHandler(void);
extern void Timer1AHandler(void);
extern void PWM0Gen0Handler(void);

#define NUM_VECTORES 155        /* 16 del núcleo + 139 del TM4C123GH6PM */

__attribute__((section(".intvecs"), used))
void (* const g_pfnVectors[NUM_VECTORES])(void) =
{
    [0]  = (void (*)(void))((uint32_t)&__STACK_END), /* Stack pointer inicial */
    [1]  = ResetISR,            /* Reset */
    [2]  = NmiSR,               /* NMI */
    [3]  = FaultISR,            /* Hard fault */
    [4]  = IntDefaultHandler,   /* MPU fault */
    [5]  = IntDefaultHandler,   /* Bus fault */
    [6]  = IntDefaultHandler,   /* Usage fault */
    [11] = IntDefaultHandler,   /* SVCall */
    [12] = IntDefaultHandler,   /* Debug monitor */
    [14] = IntDefaultHandler,   /* PendSV */
    [15] = IntDefaultHandler,   /* SysTick */
    [16 ... NUM_VECTORES - 1] = IntDefaultHandler,  /* Interrupciones de periféricos */
    
    // Tabla de vectores en la página 104 del datasheet del micro
    [26] = PWM0Gen0Handler,     /* IRQ 10: PWM0 Generador 0 -> muestreo de la BEMF */
    [35] = Timer0AHandler,
    [37] = Timer1AHandler
};

void ResetISR(void)
{
    _c_int00();                 /* también habilita la FPU */
}

/* Apaga los 6 transistores. Si el micro falla con el motor alimentado, sin esto se
 * quedarían encendidos un high-side y un low-side: corriente continua por el motor parado.
 * Solo toca un periférico si su reloj está activo (si no, el acceso daría otro fallo). */
static void apagarPuente(void)
{
    uint32_t gpios = *((volatile uint32_t *) 0x400FE608);                   /* RCGCGPIO */
    if (*((volatile uint32_t *) 0x400FE640) & 0x01)                         /* RCGCPWM: PWM0 */
        *((volatile uint32_t *) 0x40028008) &= ~0x0000001A;                 /* PWMENABLE: PB5, PE4, PB7 */
    if (gpios & 0x08) *((volatile uint32_t *) (0x40007000 + (0x01 << 2))) = 0; /* PD0: low A */
    if (gpios & 0x02) *((volatile uint32_t *) (0x40005000 + (0x08 << 2))) = 0; /* PB3: low B */
    if (gpios & 0x20) *((volatile uint32_t *) (0x40025000 + (0x04 << 2))) = 0; /* PF2: low C */
}

/* Si al pausar el debugger te encuentras en alguna de estas, el micro ha fallado */
static void NmiSR(void)             { apagarPuente(); while (1); }
static void FaultISR(void)          { apagarPuente(); while (1); }
static void IntDefaultHandler(void) { apagarPuente(); while (1); }
