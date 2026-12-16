#include "bsp_led.h"

/**
 * @brief  写单个通道
 * @param  port/pin  通道GPIO
 * @param  on        1 = 点亮该颜色，0 = 熄灭
 */
static void RGB_LED_WriteOne(GPIO_TypeDef* port, uint16_t pin, uint8_t on)
{
    uint8_t level = (on != 0U) ? (uint8_t)RGB_ACTIVE_LEVEL
                               : (uint8_t)(1U - (uint8_t)RGB_ACTIVE_LEVEL);

    if (level != 0U)
    {
        GPIO_SetBits(port, pin);
    }
    else
    {
        GPIO_ResetBits(port, pin);
    }
}

void RGB_LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RGB_RED_GPIO_CLK   | RGB_GREEN_GPIO_CLK |
                           RGB_BLUE_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_InitStructure.GPIO_Pin = RGB_RED_GPIO_PIN;
    GPIO_Init(RGB_RED_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = RGB_GREEN_GPIO_PIN;
    GPIO_Init(RGB_GREEN_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = RGB_BLUE_GPIO_PIN;
    GPIO_Init(RGB_BLUE_GPIO_PORT, &GPIO_InitStructure);

    RGB_LED_Off();
}

/**
 * @brief  设置 RGB 组合颜色
 * @param  color_mask  RGB_COLOR_RED / GREEN / BLUE / RED_GREEN / ... / ALL
 */
void RGB_LED_SetColor(uint8_t color_mask)
{
    RGB_LED_WriteOne(RGB_RED_GPIO_PORT,
                     RGB_RED_GPIO_PIN,
                     (color_mask & RGB_COLOR_RED) ? 1U : 0U);

    RGB_LED_WriteOne(RGB_GREEN_GPIO_PORT,
                     RGB_GREEN_GPIO_PIN,
                     (color_mask & RGB_COLOR_GREEN) ? 1U : 0U);

    RGB_LED_WriteOne(RGB_BLUE_GPIO_PORT,
                     RGB_BLUE_GPIO_PIN,
                     (color_mask & RGB_COLOR_BLUE) ? 1U : 0U);
}

void RGB_LED_Off(void)
{
    RGB_LED_SetColor(RGB_COLOR_OFF);
}
