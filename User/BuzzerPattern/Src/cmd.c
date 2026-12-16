#include "cmd.h"
#include "usart.h"
#include "rgb_led.h"
#include "rgb_pattern.h"
#include "beep.h"
#include "beep_pattern.h"

/* static 状态：只在本模块内可见 */
static uint8_t s_beep_enabled = 1U;  /* 蜂鸣器当前是否启用（供 K2 切换用） */
static uint8_t s_rgb_manual   = 0U;  /* 1=灯被串口命令接管，暂停七色灯自动循环 */
static uint8_t s_beep_manual  = 0U;  /* 1=蜂鸣器被串口命令接管，暂停两短一长状态机 */

void CMD_Init(void)
{
    s_beep_enabled = 1U;
    s_rgb_manual   = 0U;
    s_beep_manual  = 0U;
}

/**
 * @brief  处理串口命令，主循环周期调用
 * @note   灯未被串口接管时才推进七色灯循环，否则命令设的颜色会被状态机覆盖
 */
void CMD_Process(void)
{
    uint8_t cmd;

    if (s_rgb_manual == 0U)
    {
        RgbPattern_Process();
    }

    cmd = USART1_GetCmd();
    switch (cmd)
    {
        case USART_CMD_LED_ON:      /* '1' 灯亮（RGB 全亮，暂停自动循环） */
            s_rgb_manual = 1U;
            RGB_LED_SetColor(RGB_COLOR_ALL);
            break;

        case USART_CMD_LED_OFF:     /* '2' 灯灭 */
            s_rgb_manual = 1U;
            RGB_LED_Off();
            break;

        case USART_CMD_BEEP_ON:     /* '3' 蜂鸣器持续响 */
            s_beep_manual  = 1U;    /* 停掉状态机，避免它自动翻转 GPIO */
            s_beep_enabled = 1U;
            BeepPattern_Stop();
            BEEP_On();
            break;

        case USART_CMD_BEEP_OFF:    /* '4' 蜂鸣器熄灭 */
            s_beep_manual  = 1U;
            s_beep_enabled = 0U;
            BeepPattern_Stop();
            BEEP_Off();
            break;

        case USART_CMD_ALL_STOP:    /* '0' 灯灭 + 蜂鸣器停 */
            s_rgb_manual   = 1U;
            s_beep_manual  = 1U;
            s_beep_enabled = 0U;
            RGB_LED_Off();
            BeepPattern_Stop();
            BEEP_Off();
            break;

        default:                    /* 无命令 */
            break;
    }
}

void CMD_NotifyKey1(void)
{
    /* K1：解除灯的手动接管，七色灯从“红”重新自动循环 */
    s_rgb_manual = 0U;
    RgbPattern_Start();
    USART1_SendByte('1');           /* 串口回显按键标记 */
}

void CMD_NotifyKey2(void)
{
    /* K2：解除蜂鸣器的手动接管，静音/恢复两短一长 */
    USART1_SendByte('2');           /* 串口回显按键标记 */
    s_beep_manual  = 0U;
    s_beep_enabled = (uint8_t)(!s_beep_enabled);
    if (s_beep_enabled != 0U)
    {
        BeepPattern_Start();
    }
    else
    {
        BeepPattern_Stop();
    }
}
