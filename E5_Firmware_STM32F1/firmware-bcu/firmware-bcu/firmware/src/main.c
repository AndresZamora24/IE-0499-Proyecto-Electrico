/*
   Firmware de la Base Control Unit (BCU) - Proyecto IE-0499
   Se utiliza la Bluepill del STM32F103C8 con libopencm3
 
   Funcionamiento general:
      1) Se incluyen las librerias necesarias para configurar y activar perifericos
      2) Se configuran los relojes, los GPIO y la pantalla OLED.
      3) En un ciclo infinito se identifica qué PCB (cartucho) está conectada
        leyendo los pines PB12, PB13 y PB14.
      4) Según el código leído, se entra a un "if" que configura los
        periféricos de ese cartucho, lee las señales, quita el
        acondicionamiento y calcula el resultado.
      5) Al final se llama a desplegar_resultado() para mostrarlo en la OLED.
 */

/*
   Se incluyen las bibliotecas de los perifercios
*/
#include <stdio.h>                      /* snprintf: armar texto con números */
#include <math.h>                       /* fabsf y log10f                    */
#include <libopencm3/stm32/rcc.h>       /* relojes de los periféricos        */
#include <libopencm3/stm32/gpio.h>      /* configuración de pines            */
#include <libopencm3/stm32/adc.h>       /* convertidor analógico-digital     */
#include <libopencm3/stm32/timer.h>     /* timer para la frecuencia del 555  */
#include <libopencm3/cm3/systick.h>     /* base de tiempo de 1 ms            */
#include "oled.h"                       /* pantalla OLED (oled.c)            */

/*
  Se hacen los "defines" para establecer las constantes necesarias para identificar PCBs, establecer valores esperados de parametros y calcular porcentajes
  */

/*  Códigos de cada PCB, leídos  en los pines PB14 PB13 PB12 */
/* Un pin conectado a GND en el cartucho se lee como 0, abierto se lee 1.     */
#define PCB_VACIA         7     /* 111: no hay cartucho (pull-ups)           */
#define PCB_VOFFSET       1     /* 001                                       */
#define PCB_CMRR          2     /* 010                                       */
#define PCB_GANANCIA      3     /* 011                                       */
#define PCB_BIAS          4     /* 100                                       */
#define PCB_LM555         5     /* 101                                       */

/* Defines del ADC */
#define VDDA              3.30f 
#define MUESTRAS          16    /* La cantidad de muestras a tomar para hacer un promedio y calcular el porcentaje de error  */

/* Divisores del LM555  */
#define DIVISOR_TH_555    (1.0f / 3.0f)  /* R2/(R1+R2) del divisor de TH */
#define DIVISOR_CV_555    (1.0f / 3.0f)  /* R2/(R1+R2) del divisor de CV */

/* Etapas INA114 de cada línea del ADC 
 Se setean los defines de Offset y ganancia para los circuitos de medicion que usan el INA11BP
  Si una línea NO pasa por un INA114, deja GANANCIA = 1 y OFFSET = 0.
 */

/*Defines del  Cartucho Voffset */
#define GANANCIA_INA_VOS_741      56.0f   /* PA0 */
#define OFFSET_INA_VOS_741        1.5f
#define GANANCIA_INA_VOS_353      15.21f /* PA1: RG ajustada con trimmer */
#define OFFSET_INA_VOS_353        1.5f   /* VREF del INA114         */

/* Defines del Cartucho CMRR solo LM741
 * PA0 y PA1 vienen de salidas de INA114; PA2 y PA3 vienen de buffers
 * (ganancia 1, sin INA114), por eso no tienen defines aquí.          */
#define GANANCIA_INA_CMRR_VOS1    1.0f   /* PA0: Vos1 */
#define OFFSET_INA_CMRR_VOS1      0.0f
#define GANANCIA_INA_CMRR_VOS2    1.0f   /* PA1: Vos2 */
#define OFFSET_INA_CMRR_VOS2      0.0f

/* Cartucho Ganancia diferencial(Falta que Walther me pase estos datos de su circuito) */
#define GANANCIA_INA_AD_741       1.0f   /* PA0 */
#define OFFSET_INA_AD_741         0.0f
#define GANANCIA_INA_AD_353       1.0f   /* PA1 */
#define OFFSET_INA_AD_353         0.0f

/* Cartucho Corriente de bias */
#define GANANCIA_INA_IB_741       1.0f   /* PA0 */
#define OFFSET_INA_IB_741         0.0f
#define GANANCIA_INA_IB_353       1.0f   /* PA1 */
#define OFFSET_INA_IB_353         0.0f

/* --- Parámetros de los circuitos de prueba (TODO) ------------------------- */
#define GANANCIA_VOS      11.0f    /* 1 + R8/R5 = 1 + 10k/1k (741 y LF353)    */
#define GANANCIA_CMRR     1.0f     /* ganancia entre el 741 y el INA114 (1 si no hay) */
#define VIN_DIFERENCIAL   0.010f   /* entrada diferencial aplicada (V)       */
#define R_BIAS            1.0e6f   /* resistencia del medidor de bias (ohm)  */
#define GANANCIA_BIAS     1.0f
#define RA_555            12e3f
#define RB_555            33e3f    /* trimmer + 1k de seguridad              */
#define C_555             10e-9f
#define VCC_555           9.0f

/* Límites Offset de datasheet del LM741 y del LF353 
 Esto se hace porque  Voffset, Ib y CMRR dependen de cada chip, osea  no hay un valor correcto solo un rango correcto.
  Por eso no se calcula % de error, sino si el chip cumple el límite.
*/
#define VOS_741_MAX        5.0f    /* mV*/
#define VOS_353_MAX        10.0f   /* mV*/
#define IB_741_MAX         500.0f  /* nA */
#define IB_353_MAX         0.2f    /* nA */
#define CMRR_741_MIN       95.0f   /* dB (Valor tipico) */

/* --- Detección de socket vacío ---------------------------------------------
 * Sin chip, la salida del circuito de prueba queda en ~0 V (R8 y R5 la
 * llevan a tierra) y el resultado sale ~0. Un 741 o LF353 real casi nunca
 * tiene un offset menor a estos umbrales, así que se interpreta como
 * "no hay chip". Si OFFSET_INA_xxx no es exacto, una lectura sin chip puede
 * quedar un poco arriba del umbral: mide el pin con el socket vacío y usa
 * ese voltaje como OFFSET_INA_xxx.
 * El LF353 no se revisa en corriente de bias: su Ib real (~50 pA) también
 * da ~0 y no se puede distinguir de un socket vacío.                      */
#define UMBRAL_SIN_CHIP_VOS  0.05f  /* mV, offset referido a la entrada   */
#define UMBRAL_SIN_CHIP_IB   1.0f   /* nA, solo LM741 (típico 80 nA)      */
#define SIN_CHIP             (-1)   /* valor especial para cumple[]       */
#define UMBRAL_SIN_CHIP_AD   1.0f   /* V/V: sin chip la salida queda en ~0 */

/* --- Valores esperados por diseño o valor de datasheets*/
#define AD_ESPERADA        10.0f   /* V/V, TODO: Rf/Ri del circuito          */

/* VARIABLES GLOBALES */

/* Contador de milisegundos, lo incrementa la interrupción del SysTick */
volatile uint32_t milisegundos = 0;


/* ==========================================================================
 *  TIEMPO
 *  El SysTick genera una interrupción cada 1 ms. Se usa para esperas y
 *  para no quedarse esperando para siempre la señal del 555.
 * ========================================================================== */

void sys_tick_handler(void)
{
    milisegundos++;
}

void esperar_ms(uint32_t ms)
{
    uint32_t inicio = milisegundos;
    while (milisegundos - inicio < ms);
}

/* FUNCIONES QUE INICIAN LOS CLOCKS DE LOS PERIFERICOS */

void iniciar_clocks(void)
{
    /* Cristal externo de 8 MHz multiplicado por el PLL a 72 MHz */
    rcc_clock_setup_pll(&rcc_hse_configs[RCC_CLOCK_HSE8_72MHZ]);

    /* SysTick: 72 MHz / 72000 = una interrupción cada 1 ms */
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);
    systick_set_reload(72000 - 1);
    systick_interrupt_enable();
    systick_counter_enable();

    /* Relojes de los periféricos permanentes */
    rcc_periph_clock_enable(RCC_GPIOA);   /* PA0-PA3: medición         */
    rcc_periph_clock_enable(RCC_GPIOB);   /* PB6-PB7 I2C, PB12-PB14 ID */
    rcc_periph_clock_enable(RCC_GPIOC);   /* PC13: LED                 */
    rcc_periph_clock_enable(RCC_AFIO);    /* funciones alternativas    */
    rcc_periph_clock_enable(RCC_I2C1);    /* pantalla OLED (oled.c)    */
}

/*  CONFIGURAR LOS  GPIO */

void configurar_gpio(void)
{
    /* PC13: LED de la Blue Pill, parpadea mientras el programa corre */
    gpio_set_mode(GPIOC, GPIO_MODE_OUTPUT_2_MHZ, GPIO_CNF_OUTPUT_PUSHPULL, GPIO13);

    /* PB12-PB14: entradas que leen los ID de cada cartucho o circuito */
    gpio_set_mode(GPIOB, GPIO_MODE_INPUT, GPIO_CNF_INPUT_PULL_UPDOWN,
                  GPIO12 | GPIO13 | GPIO14);
    gpio_set(GPIOB, GPIO12 | GPIO13 | GPIO14);   /* 1 = pull-up, 0 = pull-down */

    /* PB6 (SCL) y PB7 (SDA): función  de I2C, open drain, para comunicarse con la pantalla OLED */
    gpio_set_mode(GPIOB, GPIO_MODE_OUTPUT_50_MHZ, GPIO_CNF_OUTPUT_ALTFN_OPENDRAIN,
                  GPIO6 | GPIO7);

    /* PA0-PA3: entradas analógicas que leen las senales */
    gpio_set_mode(GPIOA, GPIO_MODE_INPUT, GPIO_CNF_INPUT_ANALOG,
                  GPIO0 | GPIO1 | GPIO2 | GPIO3);
}

/*CONFIGURAR ADC
   Habilita el reloj del ADC1 y lo calibra. Se llama dentro de cada if;
   la variable adc_listo evita repetir la calibración en cada ciclo
   .*/

int adc_listo = 0;

void configurar_adc(void)
{
    if (adc_listo)
        return;

    rcc_periph_clock_enable(RCC_ADC1);
    rcc_set_adcpre(RCC_CFGR_ADCPRE_DIV6);     /* 72 MHz / 6 = 12 MHz (máx. 14) */

    adc_power_off(ADC1);
    adc_disable_scan_mode(ADC1);              /* un canal a la vez           */
    adc_set_single_conversion_mode(ADC1);     /* una conversión por pedido   */
    adc_disable_external_trigger_regular(ADC1);
    adc_set_right_aligned(ADC1);              /* resultado de 0 a 4095       */
    adc_set_sample_time_on_all_channels(ADC1, ADC_SMPR_SMP_71DOT5CYC);

    adc_power_on(ADC1);
    esperar_ms(2);                            /* tiempo de estabilización    */
    adc_reset_calibration(ADC1);
    adc_calibrate(ADC1);

    adc_listo = 1;
}

/* ==========================================================================
 *  CONFIGURAR / APAGAR TIMER DEL LM555
 *  Solo el cartucho del 555 usa el TIM2. PA0 deja de ser analógico y pasa
 *  a ser la entrada de captura TIM2_CH1. Los otros cartuchos lo apagan y
 *  devuelven PA0 a modo analógico.
 * ========================================================================== */

int timer_listo = 0;

void configurar_timer_555(void)
{
    if (timer_listo)
        return;

    rcc_periph_clock_enable(RCC_TIM2);
    gpio_set_mode(GPIOA, GPIO_MODE_INPUT, GPIO_CNF_INPUT_FLOAT, GPIO0);

    timer_set_prescaler(TIM2, 3);             /* 72 MHz / 4 = 18 MHz          */
    timer_set_period(TIM2, 0xFFFF);           /* cuenta hasta 65535           */
    timer_ic_set_input(TIM2, TIM_IC1, TIM_IC_IN_TI1);
    timer_ic_set_filter(TIM2, TIM_IC1, TIM_IC_CK_INT_N_8);  /* ignora ruido   */
    timer_ic_set_polarity(TIM2, TIM_IC1, TIM_IC_RISING);    /* flanco subida  */
    timer_ic_enable(TIM2, TIM_IC1);
    timer_enable_counter(TIM2);

    timer_listo = 1;
}

void apagar_timer_555(void)
{
    if (!timer_listo)
        return;

    timer_disable_counter(TIM2);
    rcc_periph_clock_disable(RCC_TIM2);
    gpio_set_mode(GPIOA, GPIO_MODE_INPUT, GPIO_CNF_INPUT_ANALOG, GPIO0);

    timer_listo = 0;
}


/*
 FUNCION IDENTIFICAR PCB
  Lee PB12-PB14 y devuelve el código del cartucho (0 a 7).
  Se lee dos veces con 50 ms de diferencia hasta que ambas lecturas
  coincidan, porque los conectores de resorte rebotan al insertar la PCB.
 */

uint8_t identificar(void)
{
    uint8_t lectura1, lectura2;

    do {
        lectura1 = (gpio_get(GPIOB, GPIO12 | GPIO13 | GPIO14) >> 12) & 0x7;
        esperar_ms(50);
        lectura2 = (gpio_get(GPIOB, GPIO12 | GPIO13 | GPIO14) >> 12) & 0x7;
    } while (lectura1 != lectura2);

    return lectura1;
}

/*  FUNCIONES PARA LEER SENALES */

/* Una conversión del ADC en el canal indicado (0 = PA0, 1 = PA1, ...) */
uint16_t leer_adc(uint8_t canal)
{
    uint8_t secuencia[1] = {canal};
    adc_set_regular_sequence(ADC1, 1, secuencia);
    adc_start_conversion_direct(ADC1);
    while (!adc_eoc(ADC1));                   /* esperar fin de conversión */
    return adc_read_regular(ADC1);
}

/* Promedio de varias lecturas, convertido a volts en el pin */
float leer_voltaje(uint8_t canal)
{
    uint32_t suma = 0;
    for (int i = 0; i < MUESTRAS; i++)
        suma += leer_adc(canal);
    return ((float)suma / MUESTRAS) * VDDA / 4095.0f;
}

/* Valor mínimo de una señal que oscila (pin TH del 555), en voltios */
float leer_voltaje_minimo(uint8_t canal)
{
    uint16_t minimo = 4095;
    for (int i = 0; i < 500; i++) {
        uint16_t lectura = leer_adc(canal);
        if (lectura < minimo)
            minimo = lectura;
    }
    return minimo * VDDA / 4095.0f;
}

/* Frecuencia en PA0 midiendo 10 periodos con el TIM2. Devuelve 0 si en
   100 ms no llega ninguna señal. */
float leer_frecuencia(void)
{
    uint16_t captura_anterior, captura_actual;
    uint32_t suma_periodos = 0;
    uint32_t inicio = milisegundos;

    timer_clear_flag(TIM2, TIM_SR_CC1IF);
    while (!timer_get_flag(TIM2, TIM_SR_CC1IF)) {
        if (milisegundos - inicio > 100)
            return 0;
    }
    captura_anterior = TIM2_CCR1;

    for (int i = 0; i < 10; i++) {
        while (!timer_get_flag(TIM2, TIM_SR_CC1IF)) {
            if (milisegundos - inicio > 100)
                return 0;
        }
        captura_actual = TIM2_CCR1;
        suma_periodos += (uint16_t)(captura_actual - captura_anterior);
        captura_anterior = captura_actual;
    }

    return 18000000.0f * 10 / suma_periodos;  /* ticks de 18 MHz -> Hz */
}

/*
  FUNCION CALCULAR ERROR
   Calcula el Porcentaje de error del valor medido respecto al esperado. */

float calcular_error(float medido, float esperado)
{
    return (medido - esperado) / esperado * 100.0f;
}

/*
  FUNCION  VERIFICAR RANGO
  Es para los  parámetros que dependen de cada chip (Voffset, Ib, CMRR).
  Devuelve 1 si el valor cumple el límite del datasheet, 0 si no.
  */

int verificar_rango(float valor, float limite, int es_maximo)
{
    if (es_maximo)
        return valor <= limite;
    else
        return valor >= limite;
}

/* ==========================================================================
 *  FUNCION HAY CHIP
 *  Devuelve 1 si el valor es suficientemente grande para venir de un chip
 *  real, 0 si es prácticamente cero (socket vacío).
 * ========================================================================== */

int hay_chip(float valor, float umbral)
{
    return fabsf(valor) >= umbral;
}

/* ==========================================================================
 *  DESPLEGAR
 *  Todas las pantallas de un cartucho llevan en la primera fila su nombre
 *  y el código leído en PB14-PB12, por ejemplo "Voffset [001]".
 *
 *  desplegar_mensaje(): título y un mensaje (sin cartucho).
 *  desplegar_pcb_desconocida(): código que no corresponde a ningún cartucho.
 *  desplegar_pcb_vacia(): se identificó la PCB pero no hay chips puestos.
 *  desplegar_resultado(): por cada resultado, una línea con el valor y
 *  otra con el porcentaje de error (Ganancia, LM555).
 *  desplegar_resultado_rango(): igual, pero la segunda línea dice si el
 *  chip cumple el límite del datasheet, por ejemplo "  OK (max 5 mV)".
 * ========================================================================== */

/* Escribe en la fila 0 el nombre del cartucho y su código en binario */
void escribir_titulo(const char *nombre, uint8_t codigo)
{
    char linea[32];
    snprintf(linea, sizeof(linea), "%s [%u%u%u]", nombre,
             (codigo >> 2) & 1, (codigo >> 1) & 1, codigo & 1);
    oled_escribir(0, linea);
}

void desplegar_mensaje(const char *mensaje)
{
    oled_limpiar();
    oled_escribir(0, "BCU IE-0499");
    oled_escribir(3, mensaje);
    oled_actualizar();
}

void desplegar_pcb_desconocida(uint8_t codigo)
{
    char linea[22];

    oled_limpiar();
    oled_escribir(0, "BCU IE-0499");
    oled_escribir(3, "PCB desconocida");
    snprintf(linea, sizeof(linea), "Codigo: %u%u%u",
             (codigo >> 2) & 1, (codigo >> 1) & 1, codigo & 1);
    oled_escribir(4, linea);
    oled_actualizar();
}

void desplegar_pcb_vacia(const char *nombre, uint8_t codigo, const char *detalle)
{
    oled_limpiar();
    escribir_titulo(nombre, codigo);
    oled_escribir(3, "PCB identificada");
    oled_escribir(5, detalle);
    oled_actualizar();
}

/* presente[i] = 0 indica socket vacío para ese resultado.
   Si no se necesita revisar, se pasa NULL. */
void desplegar_resultado(const char *nombre, uint8_t codigo, const char *etiquetas[],
                         float valores[], float errores[], const char *unidades[],
                         int presente[], int cantidad)
{
    char linea[32];      /* oled_escribir() muestra solo los primeros 21 */

    oled_limpiar();
    escribir_titulo(nombre, codigo);

    for (int i = 0; i < cantidad; i++) {
        if (presente != NULL && !presente[i]) {
            snprintf(linea, sizeof(linea), "%s: --", etiquetas[i]);
            oled_escribir(1 + 2 * i, linea);
            oled_escribir(2 + 2 * i, "  Sin chip?");
            continue;
        }

        snprintf(linea, sizeof(linea), "%s: %.3f %s", etiquetas[i], valores[i], unidades[i]);
        oled_escribir(1 + 2 * i, linea);

        snprintf(linea, sizeof(linea), "  Error: %.1f %%", errores[i]);
        oled_escribir(2 + 2 * i, linea);
    }

    oled_actualizar();
}

void desplegar_resultado_rango(const char *nombre, uint8_t codigo, const char *etiquetas[],
                               float valores[], const char *unidades[],
                               int cumple[], float limites[], int es_maximo[],
                               int cantidad)
{
    char linea[32];      /* oled_escribir() muestra solo los primeros 21 */

    oled_limpiar();
    escribir_titulo(nombre, codigo);

    for (int i = 0; i < cantidad; i++) {
        if (cumple[i] == SIN_CHIP) {
            /* Socket vacío: no se muestra un número que no significa nada */
            snprintf(linea, sizeof(linea), "%s: --", etiquetas[i]);
            oled_escribir(1 + 2 * i, linea);
            oled_escribir(2 + 2 * i, "  Sin chip?");
            continue;
        }

        snprintf(linea, sizeof(linea), "%s: %.3f %s", etiquetas[i], valores[i], unidades[i]);
        oled_escribir(1 + 2 * i, linea);

        snprintf(linea, sizeof(linea), "  %s (%s %g %s)",
                 cumple[i] ? "OK" : "FUERA",
                 es_maximo[i] ? "max" : "min",
                 limites[i], unidades[i]);
        oled_escribir(2 + 2 * i, linea);
    }

    oled_actualizar();
}

/*
 *  PROGRAMA PRINCIPAL
  */

int main(void)
{
    uint8_t codigo;

    /* ---- Inicialización: se ejecuta una sola vez ---- */
    iniciar_clocks();
    configurar_gpio();
    configurar_oled();
    desplegar_mensaje("Iniciando...");

    while (1) {
        gpio_toggle(GPIOC, GPIO13);           /* LED: el programa sigue vivo */

        /* ---- ¿Qué cartucho está conectado? ---- */
        codigo = identificar();

        /*
           SIN CARTUCHO (111)
         */
        if (codigo == PCB_VACIA) {
            apagar_timer_555();
            desplegar_mensaje("Inserte una PCB");
        }

        /* 
           CARTUCHO VOFFSET (001)  -  PA0: Voffset 741, PA1: Voffset 353
        */
        else if (codigo == PCB_VOFFSET) {
            /* Periféricos de este cartucho: solo ADC */
            apagar_timer_555();
            configurar_adc();

            /* Lectura de señales (V en el pin) */
            float v741 = leer_voltaje(0);
            float v353 = leer_voltaje(1);

            /* Quitar el acondicionamiento (INA114 de cada línea) */
            v741 = (v741 - OFFSET_INA_VOS_741) / GANANCIA_INA_VOS_741;
            v353 = (v353 - OFFSET_INA_VOS_353) / GANANCIA_INA_VOS_353;

            /* Voffset = Vout / ganancia del circuito, en mV */
            float valores[2];
            valores[0] = fabsf(v741) / GANANCIA_VOS * 1000.0f;
            valores[1] = fabsf(v353) / GANANCIA_VOS * 1000.0f;

            /* ¿Cumple el máximo del datasheet? */
            float limites[2]   = {VOS_741_MAX, VOS_353_MAX};
            int   es_maximo[2] = {1, 1};
            int   cumple[2];
            cumple[0] = verificar_rango(valores[0], limites[0], es_maximo[0]);
            cumple[1] = verificar_rango(valores[1], limites[1], es_maximo[1]);

            /* ¿Hay chip en cada socket? */
            if (!hay_chip(valores[0], UMBRAL_SIN_CHIP_VOS)) cumple[0] = SIN_CHIP;
            if (!hay_chip(valores[1], UMBRAL_SIN_CHIP_VOS)) cumple[1] = SIN_CHIP;

            const char *etiquetas[2] = {"Vos741", "Vos353"};
            const char *unidades[2]  = {"mV", "mV"};
            if (cumple[0] == SIN_CHIP && cumple[1] == SIN_CHIP)
                desplegar_pcb_vacia("Voffset", codigo, "Sin chips en socket");
            else
                desplegar_resultado_rango("Voffset", codigo, etiquetas, valores, unidades,
                                          cumple, limites, es_maximo, 2);
        }

        /* =
           CARTUCHO CMRR (010)  -  solo LM741
           PA0: Vos1 (salida de INA114)    PA2: Vcm1 (buffer)
           PA1: Vos2 (salida de INA114)    PA3: Vcm2 (buffer)
         
          CMRR = 20 log( |Vcm2 - Vcm1| / |Vos2 - Vos1| )
           Es decir: cuánto cambia el voltaje de modo común contra cuánto
           cambia el offset que se ve a la entrada del 741.
         = */
        else if (codigo == PCB_CMRR) {
            /* Periféricos de este cartucho: solo ADC */
            apagar_timer_555();
            configurar_adc();

            /* Lectura de señales */
            float vos1 = leer_voltaje(0);
            float vos2 = leer_voltaje(1);
            float vcm1 = leer_voltaje(2);
            float vcm2 = leer_voltaje(3);

            /* Quitar el acondicionamiento de las líneas con INA114.
               Vcm1 y Vcm2 vienen de buffers: el voltaje del pin ya es el real. */
            vos1 = (vos1 - OFFSET_INA_CMRR_VOS1) / GANANCIA_INA_CMRR_VOS1 / GANANCIA_CMRR;
            vos2 = (vos2 - OFFSET_INA_CMRR_VOS2) / GANANCIA_INA_CMRR_VOS2 / GANANCIA_CMRR;

            /* Cambios entre las dos condiciones */
            float cambio_vos = fabsf(vos2 - vos1);
            float cambio_vcm = fabsf(vcm2 - vcm1);
            if (cambio_vos < 1e-9f) cambio_vos = 1e-9f;   /* evitar dividir entre 0 */
            if (cambio_vcm < 1e-9f) cambio_vcm = 1e-9f;   /* evitar log(0)          */

            /* CMRR en dB */
            float valores[1];
            valores[0] = 20.0f * log10f(cambio_vcm / cambio_vos);

            /* ¿Cumple el mínimo del datasheet? */
            float limites[1]   = {CMRR_741_MIN};
            int   es_maximo[1] = {0};
            int   cumple[1];
            cumple[0] = verificar_rango(valores[0], limites[0], es_maximo[0]);

            /* ¿Hay chip? Sin el 741, las dos lecturas de Vos quedan en ~0 */
            if (!hay_chip(vos1 * 1000.0f, UMBRAL_SIN_CHIP_VOS) &&
                !hay_chip(vos2 * 1000.0f, UMBRAL_SIN_CHIP_VOS))
                cumple[0] = SIN_CHIP;

            const char *etiquetas[1] = {"CMRR741"};
            const char *unidades[1]  = {"dB"};
            if (cumple[0] == SIN_CHIP)
                desplegar_pcb_vacia("CMRR", codigo, "Sin chip en socket");
            else
                desplegar_resultado_rango("CMRR", codigo, etiquetas, valores, unidades,
                                          cumple, limites, es_maximo, 1);
        }

        /* 
           CARTUCHO GANANCIA DIFERENCIAL (011)  -  PA0: Vout 741, PA1: Vout 353
         */
        else if (codigo == PCB_GANANCIA) {
            /* Periféricos de este cartucho: solo ADC */
            apagar_timer_555();
            configurar_adc();

            /* Lectura de señales */
            float v741 = leer_voltaje(0);
            float v353 = leer_voltaje(1);

            /* Quitar el acondicionamiento (INA114 de cada línea) */
            v741 = (v741 - OFFSET_INA_AD_741) / GANANCIA_INA_AD_741;
            v353 = (v353 - OFFSET_INA_AD_353) / GANANCIA_INA_AD_353;

            /* Ad = Vout / Vin diferencial */
            float valores[2];
            valores[0] = v741 / VIN_DIFERENCIAL;
            valores[1] = v353 / VIN_DIFERENCIAL;

            /* Porcentaje de error */
            float errores[2];
            errores[0] = calcular_error(valores[0], AD_ESPERADA);
            errores[1] = calcular_error(valores[1], AD_ESPERADA);

            /* ¿Hay chip en cada socket? Sin chip la salida queda en ~0 */
            int presente[2];
            presente[0] = hay_chip(valores[0], UMBRAL_SIN_CHIP_AD);
            presente[1] = hay_chip(valores[1], UMBRAL_SIN_CHIP_AD);

            const char *etiquetas[2] = {"Ad741", "Ad353"};
            const char *unidades[2]  = {"V/V", "V/V"};
            if (!presente[0] && !presente[1])
                desplegar_pcb_vacia("Ganancia dif.", codigo, "Sin chips en socket");
            else
                desplegar_resultado("Ganancia dif.", codigo, etiquetas, valores, errores,
                                    unidades, presente, 2);
        }

        /*
          CARTUCHO CORRIENTE DE BIAS (100)  -  PA0: Vbias 741, PA1: Vbias 353
        */
        else if (codigo == PCB_BIAS) {
            /* Periféricos de este cartucho: solo ADC */
            apagar_timer_555();
            configurar_adc();

            /* Lectura de señales */
            float v741 = leer_voltaje(0);
            float v353 = leer_voltaje(1);

            /* Quitar el acondicionamiento (INA114 de cada línea) */
            v741 = (v741 - OFFSET_INA_IB_741) / GANANCIA_INA_IB_741;
            v353 = (v353 - OFFSET_INA_IB_353) / GANANCIA_INA_IB_353;

            /* Ib = Vout / (R * ganancia), en nA */
            float valores[2];
            valores[0] = fabsf(v741) / (R_BIAS * GANANCIA_BIAS) * 1e9f;
            valores[1] = fabsf(v353) / (R_BIAS * GANANCIA_BIAS) * 1e9f;

            /* ¿Cumple el máximo del datasheet? */
            float limites[2]   = {IB_741_MAX, IB_353_MAX};
            int   es_maximo[2] = {1, 1};
            int   cumple[2];
            cumple[0] = verificar_rango(valores[0], limites[0], es_maximo[0]);
            cumple[1] = verificar_rango(valores[1], limites[1], es_maximo[1]);

            /* ¿Hay chip? Solo para el 741 (ver UMBRAL_SIN_CHIP_IB) */
            if (!hay_chip(valores[0], UMBRAL_SIN_CHIP_IB)) cumple[0] = SIN_CHIP;

            const char *etiquetas[2] = {"Ib741", "Ib353"};
            const char *unidades[2]  = {"nA", "nA"};
            desplegar_resultado_rango("Corriente bias", codigo, etiquetas, valores, unidades,
                                      cumple, limites, es_maximo, 2);
        }

        /*=
           CARTUCHO LM555 (101)  -  PA0: OUT (timer), PA1: TH, PA2: CV
         */
        else if (codigo == PCB_LM555) {
            /* Periféricos de este cartucho: TIM2 para la frecuencia y ADC */
            configurar_timer_555();
            configurar_adc();

            /* Lectura de señales */
            float frecuencia = leer_frecuencia();
            float th_minimo  = leer_voltaje_minimo(1);
            float cv         = leer_voltaje(2);

            /* Quitar el divisor resistivo (voltaje real en el 555) */
            th_minimo = th_minimo / DIVISOR_TH_555;
            cv        = cv / DIVISOR_CV_555;

            /* Valores esperados: f = 1.44/((RA+2RB)C), CV = 2/3 Vcc, TH min = 1/3 Vcc */
            float f_esperada  = 1.44f / ((RA_555 + 2.0f * RB_555) * C_555);
            float cv_esperado = VCC_555 * 2.0f / 3.0f;
            float th_esperado = VCC_555 / 3.0f;

            float valores[3] = {frecuencia, cv, th_minimo};

            /* Porcentaje de error */
            float errores[3];
            errores[0] = calcular_error(frecuencia, f_esperada);
            errores[1] = calcular_error(cv, cv_esperado);
            errores[2] = calcular_error(th_minimo, th_esperado);

            const char *etiquetas[3] = {"f", "CV", "THmin"};
            const char *unidades[3]  = {"Hz", "V", "V"};
            /* Sin oscilación (f = 0) lo más probable es que no haya chip */
            if (frecuencia == 0)
                desplegar_pcb_vacia("LM555", codigo, "No oscila: sin chip?");
            else
                desplegar_resultado("LM555", codigo, etiquetas, valores, errores,
                                    unidades, NULL, 3);
        }

        /* 
           CÓDIGO SIN CARTUCHO ASIGNADO (000 o 110)
         */
        else {
            apagar_timer_555();
            desplegar_pcb_desconocida(codigo);
        }

        esperar_ms(500);                      /* tiempo entre mediciones */
    }

    return 0;
}
