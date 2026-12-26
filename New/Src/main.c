/*
 * main.c
 *
 *  Created on: 24-Dec-2026
 *      Author: SATHVIK
 *
 *  Each button press switches the blink between slow and fast.
 *  LED solid on = a setup step failed.
 */

#include "stm32f446.h"
#include "clock.h"
#include "systick.h"
#include "gpio.h"
#include "button.h"
#include "fault.h"          /* with the other includes */
#include "crash.h"

#define LED_PORT  GPIOA
#define LED_PIN   5U
#define SLOW_MS   500U
#define FAST_MS   100U

int main(void)
{
    const gpio_config_t led = {
        .port = LED_PORT,
        .pin  = LED_PIN,
        .mode = GPIO_MODE_OUTPUT,
    };

    /* 1. Set everything up */
    fault_init();           /* first, before clock_init_180mhz() */
    clock_status_t   status = clock_init_180mhz();
    systick_status_t tick   = systick_init(SYSCLK_HZ);
    gpio_status_t    led_ok = gpio_init(&led);
    gpio_status_t    btn_ok = button_init();

    /* 2. Anything failed? LED solid on, stop here */
    if ((status != CLOCK_OK) || (tick != SYSTICK_OK) ||
        (led_ok != GPIO_OK) || (btn_ok != GPIO_OK)) {
        gpio_write(LED_PORT, LED_PIN, 1U);
        while (1) {
        }
    }

    uint32_t period      = SLOW_MS;     /* current blink speed         */
    uint32_t last_toggle = millis();    /* when the LED last changed   */
    uint32_t seen        = 0U;          /* presses already dealt with  */

    while (1) {
        /* 3. A new press? Switch speed */
    	crash_poll();
        if (button_presses() != seen) {
            seen++;
            if (period == SLOW_MS) {
                period = FAST_MS;
            } else {
                period = SLOW_MS;
            }
        }

        /* 4. Time to toggle? */
        if ((millis() - last_toggle) >= period) {
            last_toggle = millis();
            gpio_toggle(LED_PORT, LED_PIN);
        }
    }
}
