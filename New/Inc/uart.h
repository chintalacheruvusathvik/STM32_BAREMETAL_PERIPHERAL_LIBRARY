/*
 * uart.h
 *
 *  Created on: 26-Dec-2026
 *      Author: SATHVIK
 */

#ifndef UART_H_
#define UART_H_

typedef enum{
	UART_OK,
	UART_ERR_BAUD,
	UART_ERR_PIN,
	UART_ERR_TIMEOUT
}uart_status_t;

uart_status_t uart_init(uint32_t pclk_hz, uint32_t baud);
uart_status_t uart_write_char(char c);
uart_status_t uart_write(const char *text);
uart_status_t uart_write_number(uint32_t value);
uint32_t uart_read_char(char *c);



#endif /* UART_H_ */
