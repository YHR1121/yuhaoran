#ifndef __SYSTICK_H
#define __SYSTICK_H

#include "stm32f10x.h"

/* 毫秒计数器，在 SysTick_Handler 中自增 */
extern volatile uint32_t g_ms;

void SysTick_Init(void);   /* 配置为 1ms 中断，同时提供 us 延时基准 */
void delay_us(uint32_t nus);
void delay_ms(uint32_t nms);

#endif
