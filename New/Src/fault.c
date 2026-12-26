/*
 * fault.c
 *
 *  Created on: 25-Dec-2026
 *      Author: SATHVIK
 */


/* fault.c - records where and why the CPU crashed */
#include "stm32f446.h"
#include "fault.h"

static volatile fault_info_t fault_info;

void fault_init(void)
{
    SCB->CCR |= SCB_CCR_DIV_0_TRP;      /* make divide by zero a fault */
}

/* Called by HardFault_Handler, with the address of the saved registers */
void fault_report(const stack_frame_t *frame)
{
    fault_info.cfsr  = SCB->CFSR;
    fault_info.hfsr  = SCB->HFSR;
    fault_info.bfar  = SCB->BFAR;
    fault_info.frame = *frame;
    fault_info.magic = FAULT_MAGIC;     /* last: the report is complete */

    while (1) {
    }
}

/* naked: the compiler adds no code of its own, so LR and SP are untouched */
__attribute__((naked)) void HardFault_Handler(void)
{
    __asm volatile (
        "tst   lr, #4        \n"    /* bit 2: which stack was in use? */
        "ite   eq            \n"
        "mrseq r0, msp       \n"    /* 0 = main stack                 */
        "mrsne r0, psp       \n"    /* 1 = process stack (RTOS)       */
        "b     fault_report  \n"    /* r0 = its first input           */
    );
}
