/*
 * main.c
 *
 *  Created on: 24-Dec-2026
 *      Author: SATHVIK
 *
 *  The LED blinks, shines steadily or breathes. TIM2 sets its brightness.
 *  Each button press switches the blink between slow and fast.
 *  The PC can do it too, over the serial port:
 *    s = slow, f = fast, b = breathe, + and - = steady, brighter or dimmer,
 *    ? = status, n = number test, anything else is echoed.
 *  LED solid on = a setup step failed.
 */

#include <stdio.h>
#include "stm32f446.h"
#include "clock.h"
#include "systick.h"
#include "gpio.h"
#include "button.h"
#include "fault.h"
#include "crash.h"
#include "uart.h"
#include "timer.h"

#define LED_PORT    GPIOA
#define LED_PIN     5U
#define SLOW_MS     500U
#define FAST_MS     100U
#define BAUD        115200U
#define PWM_HZ      1000U       /* far too fast to see               */
#define FADE_HZ     100U        /* one step every 10 ms              */
#define LEVEL_MAX   100U        /* brightness as you see it, 0-100   */
#define LEVEL_STEP  10U

typedef enum {
    MODE_BLINK,
    MODE_STEADY,
    MODE_BREATHE
} led_mode_t;

static volatile led_mode_t mode = MODE_BLINK;   /* main writes, TIM6 handler reads */

/* The eye isn't linear: squaring makes half the level look like half the light */
static void show_level(uint32_t level)
{
    timer_pwm_set((level * level) / 10U);       /* 0-100 becomes 0-1000 */
}

/* TIM6 calls this 100 times per second, whatever main is doing */
static void fade_step(void)
{
    static uint32_t level  = 0U;
    static uint32_t rising = 1U;

    if (mode != MODE_BREATHE) {
        return;
    }
    if (rising != 0U) {
        level++;
        if (level == LEVEL_MAX) {
            rising = 0U;
        }
    } else {
        level--;
        if (level == 0U) {
            rising = 1U;
        }
    }
    show_level(level);
}

/* Prints numbers with our own code, not printf */
static void number_test(void)
{
    uart_write_number(0U);
    uart_write(" ");
    uart_write_number(7U);
    uart_write(" ");
    uart_write_number(10U);
    uart_write(" ");
    uart_write_number(4294967295U);
    uart_write("\r\n");
}

/* Does what one character asks for. Can change the blink period and the level. */
static void handle_command(char c, uint32_t *period, uint32_t *level)
{
    if (c == 's') {
        mode = MODE_BLINK;
        *period = SLOW_MS;
        printf("slow\n");
    } else if (c == 'f') {
        mode = MODE_BLINK;
        *period = FAST_MS;
        printf("fast\n");
    } else if (c == 'b') {
        mode = MODE_BREATHE;
        printf("breathe\n");
    } else if ((c == '+') || (c == '-')) {
        if ((c == '+') && (*level < LEVEL_MAX)) {
            *level += LEVEL_STEP;
        }
        if ((c == '-') && (*level > 0U)) {
            *level -= LEVEL_STEP;
        }
        mode = MODE_STEADY;             /* first stop the handler... */
        show_level(*level);             /* ...then set the LED       */
        printf("level %lu\n", *level);
    } else if (c == '?') {
        printf("presses %lu, period %lu ms, up %lu ms\n",
               button_presses(), *period, millis());
    } else if (c == 'n') {
        number_test();
    } else {
        uart_write_char(c);
    }
}

int main(void)
{
    const gpio_config_t led = {
        .port = LED_PORT,
        .pin  = LED_PIN,
        .mode = GPIO_MODE_OUTPUT,
    };

    /* 1. Set everything up */
    fault_init();
    clock_status_t   status  = clock_init_180mhz();
    systick_status_t tick    = systick_init(SYSCLK_HZ);
    gpio_status_t    btn_ok  = button_init();
    uart_status_t    uart_ok = uart_init(PCLK1_HZ, BAUD);
    timer_status_t   pwm_ok  = timer_pwm_init(TIMCLK1_HZ, PWM_HZ);
    timer_status_t   fade_ok = timer_every(TIMCLK1_HZ, FADE_HZ, fade_step);

    /* 2. Anything failed? Make the pin a normal output again, LED solid on, stop here */
    if ((status != CLOCK_OK) || (tick != SYSTICK_OK) || (btn_ok != GPIO_OK) ||
        (uart_ok != UART_OK) || (pwm_ok != TIMER_OK) || (fade_ok != TIMER_OK)) {
        (void)gpio_init(&led);
        gpio_write(LED_PORT, LED_PIN, 1U);
        while (1) {
        }
    }

    setvbuf(stdout, NULL, _IONBF, 0);   /* printf: send at once, no buffer */
    printf("\nBare-metal F446RE ready\n");

    uint32_t period      = SLOW_MS;     /* current blink speed         */
    uint32_t level       = LEVEL_MAX;   /* brightness, 0-100           */
    uint32_t led_on      = 0U;          /* blinking: on or off now?    */
    uint32_t last_toggle = millis();    /* when the LED last changed   */
    uint32_t seen        = 0U;          /* presses already dealt with  */

    while (1) {
        crash_poll();       /* does nothing unless the PC asks for a crash */

        /* 3. A new press? Switch speed */
        if (button_presses() != seen) {
            seen++;
            mode = MODE_BLINK;
            if (period == SLOW_MS) {
                period = FAST_MS;
            } else {
                period = SLOW_MS;
            }
            printf("press %lu\n", seen);
        }

        /* 4. A character from the PC? */
        char c;
        if (uart_read_char(&c) != 0U) {
            handle_command(c, &period, &level);
        }

        /* 5. Blinking, and time to change? */
        if ((mode == MODE_BLINK) && ((millis() - last_toggle) >= period)) {
            last_toggle = millis();
            led_on = !led_on;
            if (led_on != 0U) {
                show_level(level);
            } else {
                show_level(0U);
            }
        }
    }
}
