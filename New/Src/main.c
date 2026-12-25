/*
 * main.c
 *
 *  Created on: 24-Dec-2026
 *      Author: SATHVIK
 *
 *  Button held = fast blink, released = slow blink.
 *  LED solid on = a setup step failed.
 */

#include "stm32f446.h"
#include "clock.h"
#include "systick.h"
#include "gpio.h"

#define LED_PORT     GPIOA
#define LED_PIN      5U
#define BUTTON_PORT  GPIOC
#define BUTTON_PIN   13U

int main(void)
{
    /* 1. Fill in one form per pin. Anything not listed is 0 */
    const gpio_config_t led = {
        .port = LED_PORT,
        .pin  = LED_PIN,
        .mode = GPIO_MODE_OUTPUT,
    };
    const gpio_config_t button = {
        .port = BUTTON_PORT,
        .pin  = BUTTON_PIN,
        .mode = GPIO_MODE_INPUT,
    };

    /* 2. Set everything up */
    clock_status_t   status = clock_init_180mhz();
    systick_status_t tick   = systick_init(SYSCLK_HZ);
    gpio_status_t    led_ok = gpio_init(&led);
    gpio_status_t    btn_ok = gpio_init(&button);

    /* 3. Anything failed? LED solid on, stop here */
    if ((status != CLOCK_OK) || (tick != SYSTICK_OK) ||
        (led_ok != GPIO_OK) || (btn_ok != GPIO_OK)) {
        gpio_write(LED_PORT, LED_PIN, 1U);
        while (1) {
        }
    }

    /* 4. Blink. The button picks the speed */
    while (1) {
        gpio_toggle(LED_PORT, LED_PIN);
        if (gpio_read(BUTTON_PORT, BUTTON_PIN) == 0U) {   /* 0 = pressed */
            delay_ms(100U);
        } else {
            delay_ms(500U);
        }
    }
}
