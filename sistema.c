#include "registros.h"
#include "sistema.h"

// INICIALIZACIÓN

void initSys(void)
{

	//Activamos el Run Mode para los puertos B, D, E, F (los que tendran el PWM que commutara)
	SYSCTL_RCGCGPIO |= 0x3A;

	//Para poder proseguir, hay que asegurarnos que los puertos estan armados (Ready) -> se lee PRGPIO, no RCGCGPIO
	while ((SYSCTL_PRGPIO & 0x3A) != 0x3A);

	//Activamos el modulo PWM0 (PB5 = M0PWM3, PB7 = M0PWM1, PE4 = M0PWM4 -> todos en el modulo 0)
	//Bits de RCGCPWM: PWM0 = 0x01, PWM1 = 0x02
	SYSCTL_RCGCPWM |= 0x01;

	//Para poder proseguir, hay que asegurarnos que el modulo PWM0 esta armado (Ready)
	while ((SYSCTL_PRPWM & 0x01) == 0);

}

void initGPIOs(void)
{
	//Seleccionamos si cada pin funciona como GPIO (AFSEL = 0) o lo controla un periférico (AFSEL = 1)
	GPIOD_AFSEL &= ~(PD0);              //GPIO: low-side fase A
	GPIOB_AFSEL &= ~(PB3);              //GPIO: low-side fase B
	GPIOF_AFSEL &= ~(PF2 | PF3);        //GPIO: low-side fase C y salida de depuración
	GPIOD_AFSEL &= ~(PD2 | PD3 | PD6);  //GPIO: entradas BEMF (PD3 = A, PD2 = B, PD6 = C)
	GPIOB_AFSEL |= PB5;                 //Periférico (PWM): high-side fase A
	GPIOE_AFSEL |= PE4;                 //Periférico (PWM): high-side fase B
	GPIOB_AFSEL |= PB7;                 //Periférico (PWM): high-side fase C

	//Desactivamos la función analógica en los pines que usamos como digitales
	GPIOB_AMSEL &= ~(PB5 | PB7 | PB3);  //PB5, PB7 y PB3
	GPIOD_AMSEL &= ~(PD0 | PD2 | PD3 | PD6); //PD0 y entradas BEMF
	GPIOE_AMSEL &= ~(PE4);              //PE4
	GPIOF_AMSEL &= ~(PF2 | PF3);        //PF2 y PF3

	//En el Port Control (PCTL) seleccionamos la función alternativa de los pines de PWM (valor 4 = M0PWMx).
	//Los pines GPIO (PB3, PD0, PF2, PF3, PD2, PD3, PD6) se quedan con PCTL = 0, que es su valor de reset
	GPIOB_PCTL = (GPIOB_PCTL & 0xFF0FFFFF) | 0x00400000; //PB5 -> M0PWM3
	GPIOB_PCTL = (GPIOB_PCTL & 0x0FFFFFFF) | 0x40000000; //PB7 -> M0PWM1
	GPIOE_PCTL = (GPIOE_PCTL & 0xFFF0FFFF) | 0x00040000; //PE4 -> M0PWM4

	//Habilitamos la función digital (sin DEN = 1 las salidas no actúan y las entradas siempre leen 0)
	GPIOB_DEN |= (PB5 | PB7 | PB3);
	GPIOD_DEN |= (PD0 | PD2 | PD3 | PD6);
	GPIOE_DEN |= PE4;
	GPIOF_DEN |= (PF2 | PF3);

	//Estado inicial conocido: todas las salidas a nivel bajo antes de configurarlas como salida
	GPIOB_DATA &= ~(PB5 | PB7 | PB3);   //PB5, PB7 y PB3
	GPIOD_DATA &= ~(PD0);               //PD0
	GPIOE_DATA &= ~(PE4);               //PE4
	GPIOF_DATA &= ~(PF2 | PF3);         //PF2 y PF3

	//Dirección de los pines (en los pines con AFSEL = 1 la controla el periférico)
	GPIOB_DIR |= (PB5 | PB7 | PB3);     //Salidas: PB5, PB7 y PB3
	GPIOD_DIR |= (PD0);                 //Salida: PD0
	GPIOD_DIR &= ~(PD2 | PD3 | PD6);    //Entradas: PD2, PD3 y PD6 (BEMF, con pull-up externo a 3,3 V en la placa)
	GPIOE_DIR |= (PE4);                 //Salida: PE4
	GPIOF_DIR |= (PF2 | PF3);           //Salidas: PF2 y PF3
}
