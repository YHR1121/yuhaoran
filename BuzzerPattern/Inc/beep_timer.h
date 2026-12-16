#ifndef __BEEP_TIMER_H
#define __BEEP_TIMER_H

#include "stm32f10x.h"

/**
 * @brief  初始化 TIM2 为 1ms 更新中断，用于驱动蜂鸣器状态机
 * @note   APB1 定时器时钟 72MHz，7200 分频 * 10 计数 = 1kHz
 */
void BeepTimer_Init(void);

#endif /* __BEEP_TIMER_H */
