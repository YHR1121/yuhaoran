#ifndef __BSP_H
#define __BSP_H

#include "stm32f10x.h"

/*
 * 野火霸道 STM32F103ZET6 板载资源（如与你的板子不符，改这里即可）：
 *   LED1  PE5（低电平亮）
 *   LED2  PE6（低电平亮）
 *   BEEP  PB8（高电平响）
 *   KEY1  PA0（按下为低）
 *   KEY2  PC13（按下为低）
 */
#define LED1_PORT   GPIOE
#define LED1_PIN    GPIO_Pin_5
#define LED2_PORT   GPIOE
#define LED2_PIN    GPIO_Pin_6
#define BEEP_PORT   GPIOB
#define BEEP_PIN    GPIO_Pin_8
#define KEY1_PORT   GPIOA
#define KEY1_PIN    GPIO_Pin_0
#define KEY2_PORT   GPIOC
#define KEY2_PIN    GPIO_Pin_13

#define LED1_ON()      GPIO_ResetBits(LED1_PORT, LED1_PIN)
#define LED1_OFF()     GPIO_SetBits(LED1_PORT, LED1_PIN)
#define LED1_TOGGLE()  { if (GPIO_ReadOutputDataBit(LED1_PORT, LED1_PIN)) LED1_ON(); else LED1_OFF(); }

#define LED2_ON()      GPIO_ResetBits(LED2_PORT, LED2_PIN)
#define LED2_OFF()     GPIO_SetBits(LED2_PORT, LED2_PIN)
#define LED2_TOGGLE()  { if (GPIO_ReadOutputDataBit(LED2_PORT, LED2_PIN)) LED2_ON(); else LED2_OFF(); }

#define BEEP_ON()      GPIO_SetBits(BEEP_PORT, BEEP_PIN)
#define BEEP_OFF()     GPIO_ResetBits(BEEP_PORT, BEEP_PIN)
#define BEEP_TOGGLE()  { if (GPIO_ReadOutputDataBit(BEEP_PORT, BEEP_PIN)) BEEP_OFF(); else BEEP_ON(); }

void BSP_Init(void);
uint8_t KEY1_Pressed(void);   /* 消抖后返回 1 表示“刚按下” */
uint8_t KEY2_Pressed(void);

#endif
