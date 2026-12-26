/*
 * uart.c
 *
 *  Created on: 26-Dec-2026
 *      Author: SATHVIK
 */

/* uart.c - USART2 to the PC through the ST-LINK, by polling */
#include "stm32f446.h"
#include "gpio.h"
#include "uart.h"

#define UART_PORT     GPIOA
#define UART_TX_PIN   2U
#define UART_RX_PIN   3U
#define UART_AF       7U            /* AF7 = USART2 */
#define UART_TIMEOUT  100000U       /* loops: far longer than one character */
#define MAX_DIGITS    10U           /* 4294967295 has 10 digits */

uart_status_t uart_init(uint32_t pclk_hz, uint32_t baud)
{
    /* 1. Check the baud rate before touching any register */
    if (baud == 0U) {
        return UART_ERR_BAUD;
    }
    uint32_t divider = (pclk_hz + (baud / 2U)) / baud;      /* rounded */
    if ((divider < 16U) || (divider > 0xFFFFU)) {
        return UART_ERR_BAUD;
    }

    /* 2. Hand both pins to USART2 */
    const gpio_config_t tx = {
        .port = UART_PORT,
        .pin  = UART_TX_PIN,
        .mode = GPIO_MODE_AF,
        .af   = UART_AF,
    };
    const gpio_config_t rx = {
        .port = UART_PORT,
        .pin  = UART_RX_PIN,
        .mode = GPIO_MODE_AF,
        .pull = GPIO_PULL_UP,       /* an idle line is high */
        .af   = UART_AF,
    };
    if ((gpio_init(&tx) != GPIO_OK) || (gpio_init(&rx) != GPIO_OK)) {
        return UART_ERR_PIN;
    }

    /* 3. USART2 clock on */
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    (void)RCC->APB1ENR;             /* read back: gives the clock time to start */

    /* 4. Speed first, then switch it on. CR1 = 0 also means 8 data bits, no parity */
    USART2->CR1 = 0U;
    USART2->BRR = divider;
    USART2->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;

    return UART_OK;
}

uart_status_t uart_write_char(char c)
{
    uint32_t timeout = UART_TIMEOUT;

    while ((USART2->SR & USART_SR_TXE) == 0U) {     /* wait for room */
        timeout--;
        if (timeout == 0U) {
            return UART_ERR_TIMEOUT;
        }
    }
    USART2->DR = (uint8_t)c;
    return UART_OK;
}

uart_status_t uart_write(const char *text)
{
    while (*text != '\0') {
        uart_status_t result = uart_write_char(*text);
        if (result != UART_OK) {
            return result;
        }
        text++;
    }
    return UART_OK;
}

uart_status_t uart_write_number(uint32_t value)
{
    char     digits[MAX_DIGITS];
    uint32_t count = 0U;

    /* The last digit comes out first... */
    do {
        digits[count] = (char)('0' + (value % 10U));
        value /= 10U;
        count++;
    } while (value != 0U);

    /* ...so send them backwards */
    while (count > 0U) {
        count--;
        uart_status_t result = uart_write_char(digits[count]);
        if (result != UART_OK) {
            return result;
        }
    }
    return UART_OK;
}

uint32_t uart_read_char(char *c)
{
    if ((USART2->SR & USART_SR_RXNE) == 0U) {
        return 0U;
    }
    *c = (char)USART2->DR;          /* reading DR also clears RXNE */
    return 1U;
}

/* printf ends up here, with a block of text. Replaces the weak one in syscalls.c */
int _write(int file, char *ptr, int len)
{
    (void)file;
    for (int i = 0; i < len; i++) {
        if (ptr[i] == '\n') {
            (void)uart_write_char('\r');
        }
        (void)uart_write_char(ptr[i]);
    }
    return len;
}
