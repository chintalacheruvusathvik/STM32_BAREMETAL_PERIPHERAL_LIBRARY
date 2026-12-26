/*
 * nvic.c
 *
 *  Created on: 25-Dec-2026
 *      Author: SATHVIK
 */


#include "stm32f446.h"
#include "nvic.h"

void nvic_set_priority(uint32_t irq, uint32_t priority)
{
    NVIC->IPR[irq] = (uint8_t)(priority << 4);      /* only the top 4 bits exist */
}

void nvic_enable_irq(uint32_t irq)
{
    NVIC->ISER[irq / 32U] = (1U << (irq % 32U));    /* IRQ 40 -> ISER[1], bit 8 */
}
