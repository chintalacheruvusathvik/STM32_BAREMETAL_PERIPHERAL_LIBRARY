/*
 * main.c
 *
 *  Created on: 24-Dec-2026
 *      Author: SATHVIK
 *
 *  Blink at a real 500 ms using SysTick.
 *  LED solid on = clock or SysTick setup failed.
 */

#include "stm32f446.h"
#include "clock.h"
#include "systick.h"

#define LED_PIN   5U
#define BLINK_MS  500U

int main(void)
{
    /* 1. Clock first, then the 1 ms tick that counts it */
    clock_status_t   status = clock_init_180mhz();
    systick_status_t tick   = systick_init(SYSCLK_HZ);

    /* 2. LED pin setup */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    GPIOA->MODER &= ~(3U << (2U * LED_PIN));
    GPIOA->MODER |=  (1U << (2U * LED_PIN));

    /* 3. Either one failed? LED solid on, stop here */
    if ((status != CLOCK_OK) || (tick != SYSTICK_OK)) {
        GPIOA->BSRR = (1U << LED_PIN);
        while (1) {
        }
    }

    /* 4. Blink */
    while (1) {
        GPIOA->BSRR = (1U << LED_PIN);            /* on  */
        delay_ms(BLINK_MS);
        GPIOA->BSRR = (1U << (LED_PIN + 16U));    /* off */
        delay_ms(BLINK_MS);
    }
}
