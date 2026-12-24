/*
 * systick.c
 *
 *  Created on: 24-Dec-2026
 *      Author: SATHVIK
 *
 *  1 ms tick from the core's SysTick timer
 */

#include "stm32f446.h"
#include "systick.h"

/* static: private to this file. volatile: the interrupt changes it. */
static volatile uint32_t ms_ticks = 0U;

systick_status_t systick_init(uint32_t cpu_hz)
{
    uint32_t reload = (cpu_hz / 1000U) - 1U;     /* 180 MHz -> 179,999 */

    if (reload > SYSTICK_LOAD_MAX) {
        return SYSTICK_ERR_RELOAD;               /* doesn't fit in 24 bits */
    }

    SYSTICK->CTRL = 0U;                          /* stop while setting up */
    SYSTICK->LOAD = reload;                      /* where to count down from */
    SYSTICK->VAL  = 0U;                          /* clear the counter */
    SYSTICK->CTRL = SYSTICK_CTRL_CLKSOURCE |     /* use the processor clock */
                    SYSTICK_CTRL_TICKINT   |     /* interrupt at 0 */
                    SYSTICK_CTRL_ENABLE;         /* start */

    return SYSTICK_OK;
}

/* The hardware calls this every 1 ms */
void SysTick_Handler(void)
{
    ms_ticks++;
}

uint32_t millis(void)
{
    return ms_ticks;
}

void delay_ms(uint32_t ms)
{
    uint32_t start = millis();

    while ((millis() - start) < ms) {
    }
}
