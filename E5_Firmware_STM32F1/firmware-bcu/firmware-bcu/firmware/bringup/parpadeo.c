/*
 * Prueba mínima del día 1: si el LED de PC13 parpadea a 1 Hz, entonces
 * el toolchain, el flasheo por SWD y el reloj de 72 MHz están bien.
 *
 *   make blink && make flash-blink
 */
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>

int main(void)
{
    rcc_clock_setup_pll(&rcc_hse_configs[RCC_CLOCK_HSE8_72MHZ]);
    rcc_periph_clock_enable(RCC_GPIOC);
    gpio_set_mode(GPIOC, GPIO_MODE_OUTPUT_2_MHZ, GPIO_CNF_OUTPUT_PUSHPULL, GPIO13);

    for (;;) {
        gpio_toggle(GPIOC, GPIO13);
        for (volatile uint32_t i = 0; i < 3000000; i++)   /* ~0.5 s a 72 MHz */
            ;
    }
}
