/*
 * gpio.c
 *
 *  Created on: 25-Dec-2026
 *      Author: SATHVIK
 */

#include <stddef.h>
#include "gpio.h"

gpio_status_t gpio_init(const gpio_config_t *cfg)
{
    /* 1. Check the inputs before touching any register */
    if (cfg == NULL) {
        return GPIO_ERR_NULL;
    }
    if (cfg->pin > 15U) {
        return GPIO_ERR_PIN;
    }
    if (cfg->af > 15U) {
        return GPIO_ERR_AF;
    }

    /* 2. Port clock on */
    if (cfg->port == GPIOA) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    } else if (cfg->port == GPIOC) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    } else {
        return GPIO_ERR_PORT;
    }
    (void)RCC->AHB1ENR;                 /* read back: gives the clock time to start */

    GPIO_TypeDef *port = cfg->port;
    uint32_t pos2 = cfg->pin * 2U;      /* 2 bits per pin */

    /* 3. Output type (1 bit), speed and pull (2 bits each) */
    port->OTYPER  &= ~(1U << cfg->pin);
    port->OTYPER  |=  ((uint32_t)cfg->otype << cfg->pin);
    port->OSPEEDR &= ~(3U << pos2);
    port->OSPEEDR |=  ((uint32_t)cfg->speed << pos2);
    port->PUPDR   &= ~(3U << pos2);
    port->PUPDR   |=  ((uint32_t)cfg->pull << pos2);

    /* 4. Alternate function: AFR[0] = pins 0-7, AFR[1] = pins 8-15 */
    if (cfg->mode == GPIO_MODE_AF) {
        uint32_t index = cfg->pin / 8U;
        uint32_t pos4  = (cfg->pin % 8U) * 4U;
        port->AFR[index] &= ~(0xFU << pos4);
        port->AFR[index] |=  (cfg->af << pos4);
    }

    /* 5. Mode last, so the pin only drives when it is fully set up */
    port->MODER &= ~(3U << pos2);
    port->MODER |=  ((uint32_t)cfg->mode << pos2);

    return GPIO_OK;
}

void gpio_write(GPIO_TypeDef *port, uint32_t pin, uint32_t value)
{
    if (value != 0U) {
        port->BSRR = (1U << pin);           /* high */
    } else {
        port->BSRR = (1U << (pin + 16U));   /* low  */
    }
}

uint32_t gpio_read(const GPIO_TypeDef *port, uint32_t pin)
{
    return (port->IDR >> pin) & 1U;
}

void gpio_toggle(GPIO_TypeDef *port, uint32_t pin)
{
    gpio_write(port, pin, ((port->ODR >> pin) & 1U) == 0U);
}
