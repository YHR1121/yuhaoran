#ifndef __BSP_SYSTICK_H
#define __BSP_SYSTICK_H

#include "stm32f10x.h"

/* Configure SysTick as 1ms time base */
void SysTick_Init(void);

/* Called by SysTick_Handler in stm32f10x_it.c */
void TimingDelay_Decrement(void);

/* Blocking delay, unit: ms */
void Delay_ms(uint32_t ms);

/* Get elapsed milliseconds since SysTick_Init */
uint32_t SysTick_GetTick(void);

#endif /* __BSP_SYSTICK_H */
