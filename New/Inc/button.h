/*
 * button.h
 *
 *  Created on: 25-Dec-2026
 *      Author: SATHVIK
 */

#ifndef BUTTON_H_
#define BUTTON_H_
#include <stdint.h>
#include "gpio.h"

gpio_status_t button_init(void);
uint32_t      button_presses(void);



#endif /* BUTTON_H_ */
