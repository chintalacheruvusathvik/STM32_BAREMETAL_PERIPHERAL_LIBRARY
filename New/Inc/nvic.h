/*
 * nvic.h
 *
 *  Created on: 25-Dec-2026
 *      Author: SATHVIK
 */

#ifndef NVIC_H_
#define NVIC_H_
#include <stdint.h>

void nvic_set_priority(uint32_t irq, uint32_t priority);
void nvic_enable_irq(uint32_t irq);


#endif /* NVIC_H_ */
