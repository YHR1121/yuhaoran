#include "led_task.h"
#include "app_config.h"
#include "bsp_led.h"

/* 点亮顺序：红 → 绿 → 蓝 → 红绿 → 红蓝 → 绿蓝 → 红绿蓝 */
static const uint8_t s_colors[] = {
    RGB_COLOR_RED,
    RGB_COLOR_GREEN,
    RGB_COLOR_BLUE,
    RGB_COLOR_RED_GREEN,
    RGB_COLOR_RED_BLUE,
    RGB_COLOR_GREEN_BLUE,
    RGB_COLOR_ALL
};
#define COLOR_COUNT   (sizeof(s_colors) / sizeof(s_colors[0]))
#define STEP_MS       500U

/**
 * @brief  七色灯任务（低优先级，周期循环）
 *         - 默认：按 s_colors 顺序每 500ms 换一色，循环
 *         - 收到任务通知：切换控制模式（重启/常亮/全灭）
 */
void LED_Task(void *argument)
{
    uint8_t index = 0U;
    uint32_t notify;
    uint8_t manual = 0U;   /* 1=手动接管（常亮/全灭），暂停自动循环 */

    (void)argument;

    for (;;)
    {
        if (!manual)
        {
            /* 自动循环：输出当前颜色，并指向下一色 */
            RGB_LED_SetColor(s_colors[index]);
            index = (uint8_t)((index + 1U) % COLOR_COUNT);
        }

        /* 阻塞等待一步时长（让出 CPU）；期间若收到控制通知会立即唤醒处理 */
        if (xTaskNotifyWait(0U, 0xFFFFFFFFU, &notify, pdMS_TO_TICKS(STEP_MS)) == pdTRUE)
        {
            switch (notify)
            {
                case CTRL_RESTART:
                    index = 0U;
                    manual = 0U;
                    break;

                case CTRL_LED_ON:
                    manual = 1U;
                    RGB_LED_SetColor(RGB_COLOR_ALL);
                    break;

                case CTRL_LED_OFF:
                    manual = 1U;
                    RGB_LED_Off();
                    break;

                default:
                    break;
            }
        }
    }
}
