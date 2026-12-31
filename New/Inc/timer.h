/*
 * timer.h
 *
 *  Created on: 31-Dec-2026
 *      Author: SATHVIK
 */

#ifndef TIMER_H_
#define TIMER_H_

#include <stdint.h>

#define TIMER_DUTY_MAX 1000U        /* duty in thousandths: 250 = 25% */

typedef enum {
    TIMER_OK,
    TIMER_ERR_RATE,                 /* that frequency isn't possible */
    TIMER_ERR_PIN,
    TIMER_ERR_NULL                  /* no function given             */
} timer_status_t;

timer_status_t timer_pwm_init(uint32_t timer_hz, uint32_t pwm_hz);
void           timer_pwm_set(uint32_t duty);
timer_status_t timer_every(uint32_t timer_hz, uint32_t rate_hz, void (*function)(void));


#endif /* TIMER_H_ */
