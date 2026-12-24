/*
 * systick.h
 *
 *  Created on: 24-Dec-2026
 *      Author: SATHVIK
 */

#ifndef SYSTICK_H_
#define SYSTICK_H_

#include <stdint.h>

typedef enum{
	SYSTICK_OK,
	SYSTICK_ERR_RELOAD
}systick_status_t;

systick_status_t systick_init(uint32_t cpu_hz);
uint32_t millis(void);
void delay_ms(uint32_t ms);


#endif /* SYSTICK_H_ */
