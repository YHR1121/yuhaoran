#include "rgb_pattern.h"
#include "rgb_led.h"
#include "delay.h"

static RgbPatternState s_state       = RGB_ST_RED;
static uint32_t        s_state_start = 0U;

/**
 * @brief  进入新状态：记录时间戳，并输出对应颜色
 */
static void RgbPattern_Enter(RgbPatternState next)
{
    s_state       = next;
    s_state_start = Delay_GetTicks();

    switch (next)
    {
        case RGB_ST_RED:        RGB_LED_SetColor(RGB_COLOR_RED);       break;
        case RGB_ST_GREEN:      RGB_LED_SetColor(RGB_COLOR_GREEN);     break;
        case RGB_ST_BLUE:       RGB_LED_SetColor(RGB_COLOR_BLUE);      break;
        case RGB_ST_RED_GREEN:  RGB_LED_SetColor(RGB_COLOR_RED_GREEN); break;
        case RGB_ST_RED_BLUE:   RGB_LED_SetColor(RGB_COLOR_RED_BLUE);  break;
        case RGB_ST_GREEN_BLUE: RGB_LED_SetColor(RGB_COLOR_GREEN_BLUE);break;
        case RGB_ST_ALL:        RGB_LED_SetColor(RGB_COLOR_ALL);       break;
        default:                RGB_LED_Off();                         break;
    }
}

void RgbPattern_Init(void)
{
    /* 初始化完成后从"红"开始循环 */
    RgbPattern_Enter(RGB_ST_RED);
}

void RgbPattern_Start(void)
{
    RgbPattern_Enter(RGB_ST_RED);
}

void RgbPattern_Stop(void)
{
    s_state = RGB_ST_RED;
    RGB_LED_Off();
}

/**
 * @brief  非阻塞状态机，主循环周期调用即可
 *
 * 红 -> 绿 -> 蓝 -> 红绿 -> 红蓝 -> 绿蓝 -> 红绿蓝 -> 红 ...
 */
void RgbPattern_Process(void)
{
    uint32_t elapsed = Delay_GetTicks() - s_state_start;

    switch (s_state)
    {
        case RGB_ST_RED:
            if (elapsed >= RGB_T_RED_MS)
                RgbPattern_Enter(RGB_ST_GREEN);
            break;

        case RGB_ST_GREEN:
            if (elapsed >= RGB_T_GREEN_MS)
                RgbPattern_Enter(RGB_ST_BLUE);
            break;

        case RGB_ST_BLUE:
            if (elapsed >= RGB_T_BLUE_MS)
                RgbPattern_Enter(RGB_ST_RED_GREEN);
            break;

        case RGB_ST_RED_GREEN:
            if (elapsed >= RGB_T_RED_GREEN_MS)
                RgbPattern_Enter(RGB_ST_RED_BLUE);
            break;

        case RGB_ST_RED_BLUE:
            if (elapsed >= RGB_T_RED_BLUE_MS)
                RgbPattern_Enter(RGB_ST_GREEN_BLUE);
            break;

        case RGB_ST_GREEN_BLUE:
            if (elapsed >= RGB_T_GREEN_BLUE_MS)
                RgbPattern_Enter(RGB_ST_ALL);
            break;

        case RGB_ST_ALL:
            if (elapsed >= RGB_T_ALL_MS)
                RgbPattern_Enter(RGB_ST_RED);
            break;

        default:
            RgbPattern_Enter(RGB_ST_RED);
            break;
    }
}

RgbPatternState RgbPattern_GetState(void)
{
    return s_state;
}
