/*
 * clock.h
 *
 *  Created on: 18-Dec-2026
 *      Author: SATHVIK
 */

#ifndef CLOCK_H_
#define CLOCK_H_
#define SYSCLK_HZ 180000000UL
#define PCLK1_HZ  45000000UL     /* APB1: SYSCLK / 4 */
#define TIMCLK1_HZ 90000000UL
typedef enum {
	CLOCK_OK,
	CLOCK_ERR_HSI,
	CLOCK_ERR_FLASH,
	CLOCK_ERR_OVERDRIVE,
	CLOCK_ERR_PLL,
	CLOCK_ERR_SWITCH
}clock_status_t;

clock_status_t clock_init_180mhz(void);

#endif /* CLOCK_H_ */
