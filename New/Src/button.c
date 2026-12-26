/*
 * button.c
 *
 *  Created on: 25-Dec-2026
 *      Author: SATHVIK
 */


#include "stm32f446.h"
#include "gpio.h"
#include "nvic.h"
#include "systick.h"
#include "button.h"

#define BUTTON_PIN       13U
#define BUTTON_LINE      (1U << BUTTON_PIN)
#define BUTTON_PRIORITY  5U
#define DEBOUNCE_MS      50U

/* Only the handler writes these. Everyone else only reads. */
static volatile uint32_t edges     = 0U;    /* every edge, bounces too */
static volatile uint32_t presses   = 0U;    /* real presses            */
static volatile uint32_t last_edge = 0U;    /* time of the last edge   */

gpio_status_t button_init(void)
{
    /* 1. Pin as input */
    const gpio_config_t button = {
        .port = GPIOC,
        .pin  = BUTTON_PIN,
        .mode = GPIO_MODE_INPUT,
    };
    gpio_status_t result = gpio_init(&button);
    if (result != GPIO_OK) {
        return result;
    }

    /* 2. SYSCFG clock on, then connect line 13 to port C */
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
    (void)RCC->APB2ENR;                     /* read back: gives the clock time to start */
    SYSCFG->EXTICR[3] &= ~(0xFU << 4);
    SYSCFG->EXTICR[3] |=  (2U << 4);        /* 2 = port C */

    /* 3. React to both edges */
    EXTI->RTSR |= BUTTON_LINE;
    EXTI->FTSR |= BUTTON_LINE;

    /* 4. Drop any old event, then switch the line on */
    EXTI->PR   = BUTTON_LINE;
    EXTI->IMR |= BUTTON_LINE;

    /* 5. NVIC last */
    nvic_set_priority(EXTI15_10_IRQn, BUTTON_PRIORITY);
    nvic_enable_irq(EXTI15_10_IRQn);

    return GPIO_OK;
}

/* The hardware calls this on every edge */
void EXTI15_10_IRQHandler(void)
{
    if ((EXTI->PR & BUTTON_LINE) != 0U) {
        EXTI->PR = BUTTON_LINE;             /* write 1 to clear: use =, not |= */

        uint32_t now   = millis();
        uint32_t quiet = now - last_edge;   /* ms since the previous edge */
        last_edge = now;
        edges++;

        /* first edge after a quiet time, and the pin is low = real press */
        if ((quiet >= DEBOUNCE_MS) && (gpio_read(GPIOC, BUTTON_PIN) == 0U)) {
            presses++;
        }
    }
}

uint32_t button_presses(void)
{
    return presses;
}
