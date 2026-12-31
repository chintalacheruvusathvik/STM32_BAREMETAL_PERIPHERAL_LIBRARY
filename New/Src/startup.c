/*
 * startup.c
 *
 *  Created on: 27-Nov-2026
 *      Author: SATHVIK
 */

/* This is the start up code, that helps us copy data from flash to ram, bss is set to zeroes*/


#include <stdint.h>

extern uint32_t _sidata; // linker symbol for soruce
extern uint32_t _sdata; // linker symbol for destination
extern uint32_t _edata; // linker symbol of end of data
extern uint32_t _sbss; // linker symbol for start of bss
extern uint32_t _ebss; // linker symbol for end of bss
extern uint32_t _estack;
extern int main(void); // declaration of main
void Reset_Handler(void);

void Default_Handler(void){
	while(1){

	}

}

void NMI_Handler(void) __attribute__((weak,alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak,alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak,alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak,alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak,alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak,alias("Default_Handler")));
void DebugMon_Handler(void) __attribute__((weak,alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak,alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak,alias("Default_Handler")));
void EXTI15_10_IRQHandler(void) __attribute__((weak,alias("Default_Handler")));
void USART2_IRQHandler(void) __attribute__((weak,alias("Default_Handler")));
void TIM6_DAC_IRQHandler(void) __attribute__((weak,alias("Default_Handler")));

void (* const vector_table[113])(void) __attribute__((section(".isr_vector"))) = {
    (void (*)(void))&_estack,   // 0  initial SP
    Reset_Handler,              // 1
    NMI_Handler,                // 2
    HardFault_Handler,          // 3
    MemManage_Handler,          // 4
    BusFault_Handler,           // 5
    UsageFault_Handler,         // 6
    0, 0, 0, 0,                 // 7-10 reserved
    SVC_Handler,                // 11
    DebugMon_Handler,           // 12
    0,                          // 13 reserved
    PendSV_Handler,             // 14
    SysTick_Handler,            // 15
	[16 + 40] = EXTI15_10_IRQHandler,   // 56: IRQ 40
	[16+38] = USART2_IRQHandler,
	[16+54] =  TIM6_DAC_IRQHandler
};



void Reset_Handler(void){  // Reset_handler at start of reset
	uint32_t *p; // pointer variable
	uint32_t *q; // pointer variable

	p = &_sidata; // p pointing to address of sidata
	q = &_sdata; // q pointing to address of sdata

	while(q < &_edata){
		*q = *p; // destination word = source word
		 p++; // moves one word
		 q++; // moves one word
	}
	uint32_t *x; // pointer variable


	for(x = &_sbss; x < &_ebss; x++){
		*x = 0; // bss set to zero

	}
	main(); // call main and run while forever
	while(1){

	}
}








