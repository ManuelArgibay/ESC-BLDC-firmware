#include "registros.h"
#include "adc.h"

volatile uint16_t adc_valor_antiguo = 0;

void initADC(void)
{
	SYSCTL_RCGCADC	|=	 0x01; //habilitamos el reloj del ADC0 (Run mode)
	SYSCTL_RCGCGPIO |=   0x10; //habilitamos el reloj del puerto E, donde esta el pin PE0 (Run mode)

    while ((SYSCTL_PRGPIO & 0x10) == 0);  //Esperamos a que el puerto E este ready
    while ((SYSCTL_PRADC  & 0x01	) == 0);  //Esperamos a que el ADC este ready

	//Inicializamos GPIO para el ADC
	GPIOE_DIR &= ~(PE0);
    GPIOE_AFSEL |=  PE0;
    GPIOE_DEN &= ~PE0;
    GPIOE_AMSEL |=  PE0;

	// Configurar el sample sequencer (SS3)

    ADC0_ACTSS &= ~0x08;       // Desactivamos el SS3. Para programar el ADC, debe estar desactivado. Esto previene ejecucion erronea durante configuracion
    ADC0_EMUX  &= ~0xF000;     // trigger event para el SS3
    ADC0_SSMUX3 = 0x03;        // configuramos el input de nuestro ADC (en nuestro caso, es el PE0, que corresponde al AIN3)
    ADC0_SSCTL3 = 0x06;        // configuramos los bits the nibble correspondientes a la muesta
    ADC0_ISC = 0x08;            // Limpiamos las flags que pueden haber pendientes
    ADC0_ACTSS |= 0x08;        // Una vez configurado, podemos habilitar SS3

}

uint32_t leerADC(void)
{
	ADC0_PSSI = 0x08;			//iniciamos la conversion

    while ((ADC0_RIS & 0x08) == 0);	//esperamos a que termine la conversion

    uint32_t valor = ADC0_SSFIFO3 & 0xFFF;	//guardamos el valor de 12 bits guardado en el registro SS3

	// Limitador: como mucho se avanza 100 cuentas por lectura
	if(valor > adc_valor_antiguo)
	{
		if(valor - adc_valor_antiguo > 100)
		{
		valor = adc_valor_antiguo + 100;
		}
	}
	else if(adc_valor_antiguo > valor)
	{
		if (adc_valor_antiguo - valor > 100)
		{
			valor = adc_valor_antiguo - 100;
		}
	}

	adc_valor_antiguo = valor;

	ADC0_ISC = 0x08;

    return valor;
}
