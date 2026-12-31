/*
 * timer.c
 *
 *  Created on: 31-Dec-2026
 *      Author: SATHVIK
 *
 *  TIM2 channel 1 makes PWM on PA5, TIM6 calls a function at a fixed rate
 */

#include <stddef.h>
#include "stm32f446.h"
#include "gpio.h"
#include "nvic.h"
#include "timer.h"

#define PWM_PORT        GPIOA
#define PWM_PIN         5U              /* LD2 */
#define PWM_AF          1U              /* AF1 = TIM2 */
#define COUNT_HZ        1000000U        /* both timers count once per microsecond */
#define TIM6_PRIORITY   6U              /* less urgent than button (5) and UART (4) */

static void (*timer_function)(void) = NULL;     /* what TIM6 calls */
static volatile uint32_t timer_updates = 0U;    /* how often it did */

/* Works out PSC and ARR. Both timers here are safe up to 16 bits. */
static timer_status_t set_rate(TIM_TypeDef *tim, uint32_t timer_hz, uint32_t rate_hz)
{
    if ((timer_hz < COUNT_HZ) || (rate_hz == 0U)) {
        return TIMER_ERR_RATE;
    }
    uint32_t prescaler = timer_hz / COUNT_HZ;       /* 90 MHz / 1 MHz = 90   */
    uint32_t period    = COUNT_HZ / rate_hz;        /* 1 MHz / 1 kHz  = 1000 */
    if ((prescaler > 65536U) || (period < 2U) || (period > 65536U)) {
        return TIMER_ERR_RATE;
    }

    tim->CR1 = 0U;                      /* stop while setting up      */
    tim->PSC = prescaler - 1U;          /* counts from 0, so minus 1  */
    tim->ARR = period - 1U;
    return TIMER_OK;
}

timer_status_t timer_pwm_init(uint32_t timer_hz, uint32_t pwm_hz)
{
    /* 1. Timer clock on */
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    (void)RCC->APB1ENR;                 /* read back: gives the clock time to start */

    /* 2. How fast */
    timer_status_t result = set_rate(TIM2, timer_hz, pwm_hz);
    if (result != TIMER_OK) {
        return result;
    }

    /* 3. Channel 1: PWM mode 1, start dark */
    TIM2->CCR1  = 0U;
    TIM2->CCMR1 = TIM_CCMR1_OC1M_PWM1 | TIM_CCMR1_OC1PE;
    TIM2->CCER  = TIM_CCER_CC1E;

    /* 4. Load PSC, ARR and CCR1 now, then start */
    TIM2->EGR = TIM_EGR_UG;
    TIM2->CR1 = TIM_CR1_ARPE | TIM_CR1_CEN;

    /* 5. Hand the pin over last, when the signal is ready */
    const gpio_config_t pin = {
        .port = PWM_PORT,
        .pin  = PWM_PIN,
        .mode = GPIO_MODE_AF,
        .af   = PWM_AF,
    };
    if (gpio_init(&pin) != GPIO_OK) {
        return TIMER_ERR_PIN;
    }
    return TIMER_OK;
}

void timer_pwm_set(uint32_t duty)
{
    if (duty > TIMER_DUTY_MAX) {
        duty = TIMER_DUTY_MAX;
    }
    uint32_t period = TIM2->ARR + 1U;
    TIM2->CCR1 = (period * duty) / TIMER_DUTY_MAX;      /* multiply first, then divide */
}

timer_status_t timer_every(uint32_t timer_hz, uint32_t rate_hz, void (*function)(void))
{
    if (function == NULL) {
        return TIMER_ERR_NULL;
    }

    /* 1. Timer clock on */
    RCC->APB1ENR |= RCC_APB1ENR_TIM6EN;
    (void)RCC->APB1ENR;

    /* 2. How often */
    timer_status_t result = set_rate(TIM6, timer_hz, rate_hz);
    if (result != TIMER_OK) {
        return result;
    }
    timer_function = function;

    /* 3. Load PSC and ARR now. That also sets UIF, so clear it */
    TIM6->EGR  = TIM_EGR_UG;
    TIM6->SR   = ~TIM_SR_UIF;
    TIM6->DIER = TIM_DIER_UIE;

    /* 4. NVIC, then start */
    nvic_set_priority(TIM6_DAC_IRQn, TIM6_PRIORITY);
    nvic_enable_irq(TIM6_DAC_IRQn);
    TIM6->CR1 = TIM_CR1_CEN;
    return TIMER_OK;
}

/* The hardware calls this every time TIM6 starts over */
void TIM6_DAC_IRQHandler(void)
{
    if ((TIM6->SR & TIM_SR_UIF) != 0U) {
        TIM6->SR = ~TIM_SR_UIF;         /* write 0 to clear. Not like EXTI! */
        timer_updates++;
        timer_function();
    }
}
