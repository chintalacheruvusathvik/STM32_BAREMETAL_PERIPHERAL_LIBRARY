/*
 * gpio.h
 *
 *  Created on: 24-Dec-2026
 *      Author: SATHVIK
 */

#ifndef GPIO_H_
#define GPIO_H_

#include <stdint.h>
#include "stm32f446.h"

/* The numbers match the register values in RM0390 */
typedef enum {
    GPIO_MODE_INPUT  = 0,     /* 00 */
    GPIO_MODE_OUTPUT = 1,     /* 01 */
    GPIO_MODE_AF     = 2,     /* 10 */
    GPIO_MODE_ANALOG = 3      /* 11 */
} gpio_mode_t;

typedef enum {
    GPIO_PUSH_PULL  = 0,
    GPIO_OPEN_DRAIN = 1
} gpio_otype_t;

typedef enum {
    GPIO_SPEED_LOW    = 0,
    GPIO_SPEED_MEDIUM = 1,
    GPIO_SPEED_FAST   = 2,
    GPIO_SPEED_HIGH   = 3
} gpio_speed_t;

typedef enum {
    GPIO_PULL_NONE = 0,
    GPIO_PULL_UP   = 1,
    GPIO_PULL_DOWN = 2
} gpio_pull_t;

/* What gpio_init reports back */
typedef enum {
    GPIO_OK,
    GPIO_ERR_NULL,            /* no config given        */
    GPIO_ERR_PORT,            /* port not supported     */
    GPIO_ERR_PIN,             /* pin above 15           */
    GPIO_ERR_AF               /* AF number above 15     */
} gpio_status_t;

/* The "form" you fill in for each pin */
typedef struct {
    GPIO_TypeDef *port;       /* GPIOA or GPIOC         */
    uint32_t      pin;        /* 0-15                   */
    gpio_mode_t   mode;
    gpio_otype_t  otype;
    gpio_speed_t  speed;
    gpio_pull_t   pull;
    uint32_t      af;         /* 0-15, only in AF mode  */
} gpio_config_t;

gpio_status_t gpio_init(const gpio_config_t *cfg);
void          gpio_write(GPIO_TypeDef *port, uint32_t pin, uint32_t value);
uint32_t      gpio_read(const GPIO_TypeDef *port, uint32_t pin);
void          gpio_toggle(GPIO_TypeDef *port, uint32_t pin);

#endif /* GPIO_H_ */
