#ifndef CONFIG_H
#define CONFIG_H

// DEFINICION PARAMETROS

#define HABILITAR_LAZO_CERRADO 1 // 0 = open loop. 1 = closeloop

#define PWM_LOAD 499 // (16 MHz (clk) / 32 kHz (pwm)- 1)

#define DUTY_MIN 574 //duty minimo (en cuentas ADC). Es el valor minimo (14%) que permite al motor girar

// Detección BEMF
#define FILTRO_RUIDO_BEMF 2   // se usara para evitar que picos de ruido se identifiquen como pasos por cero
#define IGNORAR_BEMF        4   // despues de la commutacion, se ignora durante los primeros 15 grados para evitar que la desmagnetizacion de un cruce falso (60/4 = 15)

// Close loop
#define RETARDO_MINIMO_CLKS     200 // Evita que el timer se cargue con 0 o con un valor muy pequeño, lo que haría que saltara sin control. En su lugar se carga con 200 ciclos (12,5 µs).
#define MIN_VUELTAS_ELECTRICAS 36  // 6 vueltas electricas antes de entrar en close loop (aprox 50 ms)

#endif
