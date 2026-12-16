#ifndef __BEEP_H
#define __BEEP_H

#include "stm32f10x.h"

/* ============ 野火 STM32F103 指南者 原理图配置 ============ */
/* 蜂鸣器：PA8，经三极管驱动，PA8 输出高电平时蜂鸣器响 */
#define BEEP_GPIO_PORT        GPIOA
#define BEEP_GPIO_CLK         RCC_APB2Periph_GPIOA
#define BEEP_GPIO_PIN         GPIO_Pin_8
/* 有效电平：高电平响填 1，低电平响填 0 */
#define BEEP_ACTIVE_LEVEL     1
/* ===================================================== */

#if (BEEP_ACTIVE_LEVEL != 0)
#define BEEP_ON()     GPIO_SetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)
#define BEEP_OFF()    GPIO_ResetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)
#else
#define BEEP_ON()     GPIO_ResetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)
#define BEEP_OFF()    GPIO_SetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)
#endif

void BEEP_Init(void);
void BEEP_On(void);
void BEEP_Off(void);
void BEEP_Toggle(void);

#endif /* __BEEP_H */
