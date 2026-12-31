/*
 * stm32f446.h
 *
 *  Created on: 15-Dec-2026
 *      Author: SATHVIK
 */

#ifndef STM32F446_H_
#define STM32F446_H_

#include <stdint.h>
#include <stddef.h>

#define GPIOA_BASE  0x40020000UL
#define GPIOC_BASE  0x40020800UL
#define RCC_BASE    0x40023800UL
#define FLASH_BASE  0x40023C00UL
#define PWR_BASE    0x40007000UL
#define SYSTICK_BASE 0xE000E010UL
#define SYSCFG_BASE 0x40013800UL
#define EXTI_BASE 0x40013C00UL
#define NVIC_BASE 0xE000E100UL
#define SCB_BASE 0xE000ED00UL
#define USART2_BASE 0x40004400UL
#define TIM2_BASE 0x40000000UL
#define TIM6_BASE 0x40001000UL

typedef struct {
    volatile uint32_t MODER;    /* 0x00 */
    volatile uint32_t OTYPER;   /* 0x04 */
    volatile uint32_t OSPEEDR;  /* 0x08 */
    volatile uint32_t PUPDR;    /* 0x0C */
    volatile uint32_t IDR;      /* 0x10 */
    volatile uint32_t ODR;      /* 0x14 */
    volatile uint32_t BSRR;     /* 0x18 */
    volatile uint32_t LCKR;     /* 0x1C */
    volatile uint32_t AFR[2];   /* 0x20 AFRL, 0x24 AFRH */
} GPIO_TypeDef;

typedef struct {
    volatile uint32_t CR;           /* 0x00 */
    volatile uint32_t PLLCFGR;      /* 0x04 */
    volatile uint32_t CFGR;         /* 0x08 */
    volatile uint32_t CIR;          /* 0x0C */
    volatile uint32_t AHB1RSTR;     /* 0x10 */
    volatile uint32_t AHB2RSTR;     /* 0x14 */
    volatile uint32_t AHB3RSTR;     /* 0x18 */
    uint32_t          RESERVED0;    /* 0x1C gap */
    volatile uint32_t APB1RSTR;     /* 0x20 */
    volatile uint32_t APB2RSTR;     /* 0x24 */
    uint32_t          RESERVED1[2]; /* 0x28, 0x2C gaps */
    volatile uint32_t AHB1ENR;      /* 0x30 */
    volatile uint32_t AHB2ENR;      /* 0x34 */
    volatile uint32_t AHB3ENR;      /* 0x38 */
    uint32_t          RESERVED2;    /* 0x3C gap */
    volatile uint32_t APB1ENR;      /* 0x40 */
    volatile uint32_t APB2ENR;      /* 0x44 */
} RCC_TypeDef;

typedef struct{
	volatile uint32_t CR;
	volatile uint32_t CSR;
}PWR_TypeDef;

typedef struct{
	volatile uint32_t ACR;
	volatile uint32_t KEYR;
	volatile uint32_t OPTKEYR;
	volatile uint32_t SR;
	volatile uint32_t CR;
	volatile uint32_t OPTCR;
}FLASH_TypeDef;

typedef struct{
	volatile uint32_t CTRL;
	volatile uint32_t LOAD;
	volatile uint32_t VAL;
	volatile uint32_t CALIB;
}SYSTICK_TypeDef;

typedef struct{
	volatile uint32_t MEMRMP;
	volatile uint32_t PMC;
	volatile uint32_t EXTICR[4];
}SYSCFG_TypeDef;

typedef struct{
	volatile uint32_t IMR;
	volatile uint32_t EMR;
	volatile uint32_t RTSR;
	volatile uint32_t FTSR;
	volatile uint32_t SWIER;
	volatile uint32_t PR;
}EXTI_TypeDef;

typedef struct {
    volatile uint32_t ISER[8];      /* 0x000 enable         */
    uint32_t          RESERVED0[24];
    volatile uint32_t ICER[8];      /* 0x080 disable        */
    uint32_t          RESERVED1[24];
    volatile uint32_t ISPR[8];      /* 0x100 set pending    */
    uint32_t          RESERVED2[24];
    volatile uint32_t ICPR[8];      /* 0x180 clear pending  */
    uint32_t          RESERVED3[24];
    volatile uint32_t IABR[8];      /* 0x200 active         */
    uint32_t          RESERVED4[56];
    volatile uint8_t  IPR[240];     /* 0x300 priority, one BYTE per IRQ */
} NVIC_TypeDef;

typedef struct {
    volatile uint32_t CPUID;        /* 0x00 */
    volatile uint32_t ICSR;         /* 0x04 */
    volatile uint32_t VTOR;         /* 0x08 */
    volatile uint32_t AIRCR;        /* 0x0C */
    volatile uint32_t SCR;          /* 0x10 */
    volatile uint32_t CCR;          /* 0x14 */
    volatile uint8_t  SHPR[12];     /* 0x18 */
    volatile uint32_t SHCSR;        /* 0x24 */
    volatile uint32_t CFSR;         /* 0x28 */
    volatile uint32_t HFSR;         /* 0x2C */
    volatile uint32_t DFSR;         /* 0x30 */
    volatile uint32_t MMFAR;        /* 0x34 */
    volatile uint32_t BFAR;         /* 0x38 */
} SCB_TypeDef;

typedef struct {
    volatile uint32_t SR;           /* 0x00 status        */
    volatile uint32_t DR;           /* 0x04 data          */
    volatile uint32_t BRR;          /* 0x08 baud rate     */
    volatile uint32_t CR1;          /* 0x0C control       */
    volatile uint32_t CR2;          /* 0x10 */
    volatile uint32_t CR3;          /* 0x14 */
    volatile uint32_t GTPR;         /* 0x18 */
} USART_TypeDef;

typedef struct {
    volatile uint32_t CR1;          /* 0x00 control            */
    volatile uint32_t CR2;          /* 0x04 */
    volatile uint32_t SMCR;         /* 0x08 */
    volatile uint32_t DIER;         /* 0x0C interrupt enable   */
    volatile uint32_t SR;           /* 0x10 status             */
    volatile uint32_t EGR;          /* 0x14 event generation   */
    volatile uint32_t CCMR1;        /* 0x18 channel 1-2 mode   */
    volatile uint32_t CCMR2;        /* 0x1C channel 3-4 mode   */
    volatile uint32_t CCER;         /* 0x20 channel enable     */
    volatile uint32_t CNT;          /* 0x24 the counter        */
    volatile uint32_t PSC;          /* 0x28 prescaler          */
    volatile uint32_t ARR;          /* 0x2C auto-reload        */
    uint32_t          RESERVED0;    /* 0x30 gap                */
    volatile uint32_t CCR1;         /* 0x34 channel 1 compare  */
    volatile uint32_t CCR2;         /* 0x38 */
    volatile uint32_t CCR3;         /* 0x3C */
    volatile uint32_t CCR4;         /* 0x40 */
} TIM_TypeDef;


/* Build fails if the layout is wrong */
_Static_assert(offsetof(GPIO_TypeDef, ODR)    == 0x14, "GPIO ODR offset");
_Static_assert(offsetof(GPIO_TypeDef, AFR[1]) == 0x24, "GPIO AFRH offset");
_Static_assert(offsetof(RCC_TypeDef, AHB1ENR) == 0x30, "RCC AHB1ENR offset");
_Static_assert(offsetof(RCC_TypeDef, APB1ENR) == 0x40, "RCC APB1ENR offset");
_Static_assert(offsetof(FLASH_TypeDef, OPTCR) == 0x14, "FLASH OPTCR offset");
_Static_assert(offsetof(SYSTICK_TypeDef,LOAD) ==0x04, "SYSTICK LOAD offset");
_Static_assert(offsetof(SYSCFG_TypeDef, EXTICR[3]) == 0x14, "SYSCFG EXTICR4 offset");
_Static_assert(offsetof(EXTI_TypeDef, PR) == 0x14, "EXTI PR offset");
_Static_assert(offsetof(NVIC_TypeDef, IPR) == 0x300, "NVIC IPR offset");
_Static_assert(offsetof(SCB_TypeDef, BFAR) == 0x38, "SCB BFAR offset");
_Static_assert(offsetof(USART_TypeDef,GTPR) == 0x18, "UART GTPR offset");
_Static_assert(offsetof(TIM_TypeDef, CCR1) == 0x34, "TIM CCR1 offset");

/* Place each layout at its base address */
#define GPIOA  ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOC  ((GPIO_TypeDef *)GPIOC_BASE)
#define RCC    ((RCC_TypeDef *)RCC_BASE)
#define PWR    ((PWR_TypeDef *)PWR_BASE)
#define FLASH  ((FLASH_TypeDef * )FLASH_BASE)
#define SYSTICK ((SYSTICK_TypeDef *)SYSTICK_BASE)
#define SYSCFG ((SYSCFG_TypeDef *)SYSCFG_BASE)
#define EXTI   ((EXTI_TypeDef *)EXTI_BASE)
#define NVIC   ((NVIC_TypeDef *)NVIC_BASE)
#define USART2 ((USART_TypeDef *)USART2_BASE)
#define TIM2 ((TIM_TypeDef *)TIM2_BASE)
#define TIM6 ((TIM_TypeDef *)TIM6_BASE)

/* Bit masks (your Part C answers) */
#define RCC_AHB1ENR_GPIOAEN   (1U << 0)
#define RCC_AHB1ENR_GPIOCEN   (1U << 2)
#define RCC_APB1ENR_USART2EN  (1U << 17)
#define RCC_CR_HSION  (1U << 0)
#define RCC_CR_HSIRDY (1U << 1)
#define RCC_CR_PLLON (1U << 24)
#define RCC_CR_PLLRDY ( 1U << 25)
/* RCC_PLLCFGR */
#define RCC_PLLCFGR_PLLM_Pos   0U
#define RCC_PLLCFGR_PLLM_Msk   (0x3FU  << RCC_PLLCFGR_PLLM_Pos)   /* bits 5:0   */
#define RCC_PLLCFGR_PLLN_Pos   6U
#define RCC_PLLCFGR_PLLN_Msk   (0x1FFU << RCC_PLLCFGR_PLLN_Pos)   /* bits 14:6  */
#define RCC_PLLCFGR_PLLP_Pos   16U
#define RCC_PLLCFGR_PLLP_Msk   (0x3U   << RCC_PLLCFGR_PLLP_Pos)   /* bits 17:16 */
#define RCC_PLLCFGR_PLLSRC     (1U << 22)                         /* 0 = HSI    */

/* RCC_CFGR */
#define RCC_CFGR_SW_Msk        (0x3U << 0)     /* bits 1:0   */
#define RCC_CFGR_SW_PLL        (2U   << 0)     /* 10 = PLL   */
#define RCC_CFGR_SWS_Msk       (0x3U << 2)     /* bits 3:2   */
#define RCC_CFGR_SWS_PLL       (2U   << 2)     /* 10 = PLL   */
#define RCC_CFGR_HPRE_Msk      (0xFU << 4)     /* bits 7:4   */
#define RCC_CFGR_PPRE1_Msk     (0x7U << 10)    /* bits 12:10 */
#define RCC_CFGR_PPRE1_DIV4    (5U   << 10)    /* 101 = /4   */
#define RCC_CFGR_PPRE2_Msk     (0x7U << 13)    /* bits 15:13 */
#define RCC_CFGR_PPRE2_DIV2    (4U   << 13)    /* 100 = /2   */

/* RCC_APB1ENR */
#define RCC_APB1ENR_PWREN      (1U << 28)

#define RCC_CR_HSITRIM_Pos 3U
#define RCC_CR_HSITRIM_Msk (0x1FU << RCC_CR_HSITRIM_Pos)

/* PWR_CR */
#define PWR_CR_VOS_Msk         (0x3U << 14)    /* bits 15:14, 11 = scale 1 */
#define PWR_CR_ODEN            (1U << 16)
#define PWR_CR_ODSWEN          (1U << 17)

/* PWR_CSR */
#define PWR_CSR_ODRDY          (1U << 16)
#define PWR_CSR_ODSWRDY        (1U << 17)

/* FLASH_ACR */
#define FLASH_ACR_LATENCY_Msk  (0xFU << 0)     /* bits 3:0 */
#define FLASH_ACR_LATENCY_5WS  (5U   << 0)
#define FLASH_ACR_PRFTEN       (1U << 8)
#define FLASH_ACR_ICEN         (1U << 9)
#define FLASH_ACR_DCEN         (1U << 10)

/* SysTick CTRL */
#define SYSTICK_CTRL_ENABLE     (1U << 0)      /* start the counter             */
#define SYSTICK_CTRL_TICKINT    (1U << 1)      /* interrupt when it reaches 0   */
#define SYSTICK_CTRL_CLKSOURCE  (1U << 2)      /* 1 = processor clock (180 MHz) */
#define SYSTICK_CTRL_COUNTFLAG  (1U << 16)     /* reads 1 if it has reached 0   */

/* SysTick LOAD: the largest value that fits in 24 bits */
#define SYSTICK_LOAD_MAX        0x00FFFFFFUL

#define RCC_APB2ENR_SYSCFGEN   (1U << 14)
#define EXTI15_10_IRQn         40U

#define SCB ((SCB_TypeDef *)SCB_BASE)
#define SCB_CCR_DIV_0_TRP (1U << 4)

/* USART_SR */
#define USART_SR_RXNE  (1U << 5)       /* a character has arrived     */
#define USART_SR_TXE   (1U << 7)       /* room for the next character */

/* USART_CR1 */
#define USART_CR1_RE   (1U << 2)       /* receiver on    */
#define USART_CR1_TE   (1U << 3)       /* transmitter on */
#define USART_CR1_UE   (1U << 13)      /* USART on       */
#define USART_SR_ORE   (1U << 3)
#define USART_CR1_RXNEIE (1U << 5)
#define USART2_IRQn 38U

/* RCC_APB1ENR: timer clocks */
#define RCC_APB1ENR_TIM2EN   (1U << 0)
#define RCC_APB1ENR_TIM6EN   (1U << 4)

/* Timers */
#define TIM_CR1_CEN          (1U << 0)     /* counter on                    */
#define TIM_CR1_ARPE         (1U << 7)     /* new ARR waits for the update  */
#define TIM_DIER_UIE         (1U << 0)     /* interrupt at every update     */
#define TIM_SR_UIF           (1U << 0)     /* the counter started over      */
#define TIM_EGR_UG           (1U << 0)     /* make an update happen now     */
#define TIM_CCMR1_OC1PE      (1U << 3)     /* new CCR1 waits for the update */
#define TIM_CCMR1_OC1M_PWM1  (6U << 4)     /* 110 = PWM mode 1              */
#define TIM_CCER_CC1E        (1U << 0)     /* channel 1 drives the pin      */
#define TIM6_DAC_IRQn        54U

#endif /* STM32F446_H_ */
