#include "registros.h"
#include "puente.h"

// CONMUTACIÓN

void highA(void)
{
	PWMENABLE &= ~(0x0000001A); // Desactivo todos los PWM -> PE4 = M0PWM4 = 0x00000010, PB5 = M0PWM3 = 0x00000008, PB7 = M0PWM1 = 0x00000002.
	PWMENABLE |= 0x00000008; // PB5 = M0PWM3 = 0x00000008
}

void highB(void)
{
	PWMENABLE &= ~(0x0000001A); // Desactivo todos los PWM -> PE4 = M0PWM4 = 0x00000010, PB5 = M0PWM3 = 0x00000008, PB7 = M0PWM1 = 0x00000002.
	PWMENABLE |= 0x00000010; // PE4 = M0PWM4 = 0x00000010
}

void highC(void)
{
	PWMENABLE &= ~(0x0000001A); // Desactivo todos los PWM -> PE4 = M0PWM4 = 0x00000010, PB5 = M0PWM3 = 0x00000008, PB7 = M0PWM1 = 0x00000002.
	PWMENABLE |= 0x00000002; // PB7 = M0PWM1 = 0x00000002.
}

void lowA(void)
{
	GPIOB_DATA &= ~(PB3);   // Desactivo Fase B (PB3)
	GPIOF_DATA &= ~(PF2);   // Desactivo Fase C (PF2)
	GPIOD_DATA |= PD0;      // Activo Fase A (PD0)
}

void lowB(void)
{
	GPIOF_DATA &= ~(PF2);   // Desactivo Fase C (PF2)
	GPIOD_DATA &= ~(PD0);   // Desactivo Fase A (PD0)
	GPIOB_DATA |= PB3;      // Activo Fase B (PB3)
}

void lowC(void)
{
	GPIOB_DATA &= ~(PB3);   // Desactivo Fase B (PB3)
	GPIOD_DATA &= ~(PD0);   // Desactivo Fase A (PD0)
	GPIOF_DATA |= PF2;      // Activo Fase C (PF2)
}

void allOff(void){
	GPIOD_DATA &= ~(PD0);   // Desactivo Fase A (PD0)
	GPIOB_DATA &= ~(PB3);   // Desactivo Fase B (PB3)
	GPIOF_DATA &= ~(PF2);   // Desactivo Fase C (PF2)
	PWMENABLE &= ~(0x0000001A); // Desactivo todos los PWM -> PE4 = M0PWM4 = 0x00000010, PB5 = M0PWM3 = 0x00000008, PB7 = M0PWM1 = 0x00000002.
}
