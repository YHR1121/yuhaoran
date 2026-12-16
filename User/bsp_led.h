#ifndef __RGB_LED_H
#define __RGB_LED_H

#include "stm32f10x.h"

/* ============ 野火 STM32F103 指南者 原理图配置 ============ */
/* RGB LED（共阳）：红 = PB5，绿 = PB0，蓝 = PB1 */
#define RGB_RED_GPIO_PORT      GPIOB
#define RGB_RED_GPIO_CLK       RCC_APB2Periph_GPIOB
#define RGB_RED_GPIO_PIN       GPIO_Pin_5

#define RGB_GREEN_GPIO_PORT    GPIOB
#define RGB_GREEN_GPIO_CLK     RCC_APB2Periph_GPIOB
#define RGB_GREEN_GPIO_PIN     GPIO_Pin_0

#define RGB_BLUE_GPIO_PORT     GPIOB
#define RGB_BLUE_GPIO_CLK      RCC_APB2Periph_GPIOB
#define RGB_BLUE_GPIO_PIN      GPIO_Pin_1

/* 共阳接法：低电平点亮，高电平熄灭 */
#define RGB_ACTIVE_LEVEL       0
/* ============================================================ */

/* 颜色组合用位掩码表示：bit0=红，bit1=绿，bit2=蓝 */
#define RGB_COLOR_OFF          0x00U
#define RGB_COLOR_RED          0x01U
#define RGB_COLOR_GREEN        0x02U
#define RGB_COLOR_BLUE         0x04U
#define RGB_COLOR_RED_GREEN    0x03U
#define RGB_COLOR_RED_BLUE     0x05U
#define RGB_COLOR_GREEN_BLUE   0x06U
#define RGB_COLOR_ALL          0x07U

void RGB_LED_Init(void);
void RGB_LED_SetColor(uint8_t color_mask);
void RGB_LED_Off(void);

#endif /* __RGB_LED_H */
