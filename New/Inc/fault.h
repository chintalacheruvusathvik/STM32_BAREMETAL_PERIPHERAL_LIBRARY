/*
 * fault.h
 *
 *  Created on: 25-Dec-2026
 *      Author: SATHVIK
 */

#ifndef FAULT_H_
#define FAULT_H_

#include <stdint.h>

#define FAULT_MAGIC  0xDEADBEEFUL

/* What the CPU pushes on the stack, lowest address first */
typedef struct {
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r12;
    uint32_t lr;        /* who called the function */
    uint32_t pc;        /* where it crashed        */
    uint32_t xpsr;
} stack_frame_t;

/* The crash report */
typedef struct {
    uint32_t      magic;    /* FAULT_MAGIC = a crash was recorded */
    uint32_t      cfsr;     /* why                                */
    uint32_t      hfsr;
    uint32_t      bfar;     /* bad address, if BFARVALID is set   */
    stack_frame_t frame;
} fault_info_t;

void fault_init(void);

#endif /* FAULT_H_ */
