#ifndef __BSP_EXTI_H
#define __BSP_EXTI_H

#include "stm32f10x.h"

/*
 * 野火指南者：K1 = PA0 (EXTI0)，K2 = PC13 (EXTI15_10)，按下为高。
 * 中断里把事件压入 g_keyQueue，由 key_task 处理（异步、不阻塞）。
 */
void KEY_Init(void);

#endif /* __BSP_EXTI_H */
