# Firmware del ESC sensorless para motor BLDC

Firmware bare-metal en C para la LaunchPad **TI Tiva C TM4C123GXL** (TM4C123GH6PM) que controla la placa ESC de [BLDC-ESC-PCB](https://github.com/ManuelArgibay/BLDC-ESC-PCB): conmutación trifásica de los semipuentes mediante PWM, lectura de los cruces por cero de la BEMF y consigna de velocidad por potenciómetro.

Proyecto de la asignatura *Laboratori de Sistemes Electrònics I* (Grado en Ingeniería Electrónica de Telecomunicación, Universitat de Barcelona). En desarrollo.

## Estado actual

El código accede directamente a los registros del microcontrolador (sin TivaWare) y el micro funciona con el oscilador interno de 16 MHz, sin PLL. Ya funciona el control en lazo abierto: el Timer 1A, en modo periódico y con interrupción, recorre la secuencia de conmutación de seis pasos, y la frecuencia de conmutación y el duty del PWM son proporcionales a la lectura del potenciómetro, hasta 200 Hz eléctricos. Por debajo de un umbral del ADC el motor se considera parado y se apagan todas las salidas.

Los periféricos usados son el generador PWM0 a 32 kHz para las entradas de lado alto de los drivers, GPIO para las de lado bajo y el ADC0 (secuenciador SS3) sobre PE0/AIN3 para el potenciómetro.

### Lazo cerrado sensorless (pendiente de probar en la placa)

El arranque es una rampa en lazo abierto de 4 s (duty del 18 % y luego del 14 %). Después el motor sigue en lazo abierto a velocidad fija mientras se buscan los cruces por cero de la BEMF. Cuando se detectan 12 seguidos (2 vueltas eléctricas), se cierra el lazo: cada conmutación se programa 30° después del cruce, y el potenciómetro pasa a controlar el duty.

- **Muestreo de la BEMF:** se hace con la interrupción del generador PWM0 en CMPB, una vez por periodo de PWM. Se muestrea en mitad del tiempo en bajo (duty < 50 %) o del tiempo en alto (duty ≥ 50 %), lejos de los flancos.
- **Filtrado:** tras cada conmutación se ignora 1/4 del paso (blanking). Antes de aceptar un cruce hay que ver el nivel de antes del cruce, y luego 2 muestras seguidas con el nivel de después.
- **Cruce tardío:** si a mitad de paso la fase al aire ya está al otro lado (la conmutación llegó tarde), el cruce se da por pasado y se conmuta enseguida para no perder el paso.
- **Medida del tiempo:** el SysTick, como contador libre, mide el tiempo entre cruces. Un filtro paso bajo da el periodo medio de un paso.
- **Fallos:** si no se sincroniza en 2 s, o se pierden 6 cruces seguidos en lazo cerrado, se apagan todas las salidas (estado `FALLO`, hay que resetear).
- **Depuración:** PF3 (LED verde de la LaunchPad) cambia de estado en cada cruce detectado. Las variables `estado`, `periodo_medio`, `cruces_totales` y `cruces_descartados` se pueden ver en el debugger.
- **Parámetros:** están todos al principio de `main.c`. Con `HABILITAR_LAZO_CERRADO = 0` el firmware vuelve al lazo abierto anterior.

## Asignación de pines

| Señal | Pin | Uso |
|---|---|---|
| Fase A alto / bajo | PB5 / PD0 | PWM / GPIO hacia el IR2301 A |
| Fase B alto / bajo | PE4 / PB3 | PWM / GPIO hacia el IR2301 B |
| Fase C alto / bajo | PB7 / PF2 | PWM / GPIO hacia el IR2301 C |
| BEMF A / B / C | PD3 / PD2 / PD6 | Entradas desde el LM339 |
| Potenciómetro | PE0 (AIN3) | Consigna de velocidad (lazo abierto) / duty (lazo cerrado) |
| Depuración | PF3 | Cambia en cada cruce por cero detectado |

Los pines de la BEMF salen del esquema de la PCB: el comparador con la fase A en la entrada + sale por PD3, y el de la fase B por PD2. La salida vale 1 cuando la fase está por encima del neutro virtual. El README de la PCB tiene PD2 y PD3 intercambiados.

## Cómo abrirlo

Es un proyecto de Code Composer Studio (versión basada en Theia, compilador TI Clang). Importalo con *File → Import Project* apuntando a esta carpeta; la configuración de depuración (`targetConfigs/`) usa el Stellaris In-Circuit Debug Interface de la LaunchPad.

## Autores

Manuel Argibay Molina y Max Pérez Piqué
