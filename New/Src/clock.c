/*
 * clock.c
 *
 *  Created on: 18-Dec-2026
 *      Author: SATHVIK
 *
 *  HSI 16 MHz -> PLL -> 180 MHz SYSCLK
 *    M = 8   : 16 / 8   = 2 MHz   (VCO input)
 *    N = 180 : 2 * 180  = 360 MHz (VCO output)
 *    P = 2   : 360 / 2  = 180 MHz (SYSCLK)
 *    AHB /1 = 180, APB1 /4 = 45, APB2 /2 = 90
 */

#include "stm32f446.h"
#include "clock.h"

#define HSI_TRIM  12U    /* 0-31, default 16; tuned with check_tick.py */

static const uint32_t TIMEOUT = 1000000U;

clock_status_t clock_init_180mhz(void)
{
    uint32_t t;

    /* 1. HSI on and ready */
    RCC->CR |= RCC_CR_HSION;
    t = TIMEOUT;
    while ((RCC->CR & RCC_CR_HSIRDY) == 0U) {
        if (--t == 0U) {
            return CLOCK_ERR_HSI;
        }
    }

    /* 1b. Trim HSI before the PLL uses it (lower = slower) */
    RCC->CR &= ~RCC_CR_HSITRIM_Msk;
    RCC->CR |= (HSI_TRIM << RCC_CR_HSITRIM_Pos);

    /* 2. PWR clock on, voltage scale 1 */
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    PWR->CR |= PWR_CR_VOS_Msk;                 /* 11 = scale 1 */

    /* 3. Flash: 5 wait states + prefetch + caches, then read back */
    FLASH->ACR &= ~FLASH_ACR_LATENCY_Msk;
    FLASH->ACR |= FLASH_ACR_LATENCY_5WS;
    FLASH->ACR |= FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN;
    if ((FLASH->ACR & FLASH_ACR_LATENCY_Msk) != FLASH_ACR_LATENCY_5WS) {
        return CLOCK_ERR_FLASH;
    }

    /* 4. Bus dividers: AHB /1, APB1 /4, APB2 /2 */
    RCC->CFGR &= ~(RCC_CFGR_HPRE_Msk | RCC_CFGR_PPRE1_Msk | RCC_CFGR_PPRE2_Msk);
    RCC->CFGR |= RCC_CFGR_PPRE1_DIV4 | RCC_CFGR_PPRE2_DIV2;

    /* 5. PLL: source HSI (0), M = 8, N = 180, P = /2 (00), then PLL on */
    RCC->PLLCFGR &= ~(RCC_PLLCFGR_PLLM_Msk | RCC_PLLCFGR_PLLN_Msk |
                      RCC_PLLCFGR_PLLP_Msk | RCC_PLLCFGR_PLLSRC);
    RCC->PLLCFGR |= (8U << RCC_PLLCFGR_PLLM_Pos) | (180U << RCC_PLLCFGR_PLLN_Pos);
    RCC->CR |= RCC_CR_PLLON;

    /* 6. Over-drive: enable, wait, switch, wait */
    PWR->CR |= PWR_CR_ODEN;
    t = TIMEOUT;
    while ((PWR->CSR & PWR_CSR_ODRDY) == 0U) {
        if (--t == 0U) {
            return CLOCK_ERR_OVERDRIVE;
        }
    }
    PWR->CR |= PWR_CR_ODSWEN;
    t = TIMEOUT;
    while ((PWR->CSR & PWR_CSR_ODSWRDY) == 0U) {
        if (--t == 0U) {
            return CLOCK_ERR_OVERDRIVE;
        }
    }

    /* 7. Wait for PLL lock */
    t = TIMEOUT;
    while ((RCC->CR & RCC_CR_PLLRDY) == 0U) {
        if (--t == 0U) {
            return CLOCK_ERR_PLL;
        }
    }

    /* 8. Switch SYSCLK to PLL, wait until the status confirms */
    RCC->CFGR &= ~RCC_CFGR_SW_Msk;
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    t = TIMEOUT;
    while ((RCC->CFGR & RCC_CFGR_SWS_Msk) != RCC_CFGR_SWS_PLL) {
        if (--t == 0U) {
            return CLOCK_ERR_SWITCH;
        }
    }

    return CLOCK_OK;
}
