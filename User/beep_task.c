#include "beep_task.h"
#include "app_config.h"
#include "bsp_beep.h"

/* 两短一长的节拍：响150 停150 响150 停150 响600 停1000（ms）
   0 = 响，非0 = 停 */
static const struct
{
    uint16_t ms;
    uint8_t  off;
} s_seq[] = {
    { 150U, 0U }, { 150U, 1U },
    { 150U, 0U }, { 150U, 1U },
    { 600U, 0U }, { 1000U, 1U }
};
#define SEQ_COUNT   (sizeof(s_seq) / sizeof(s_seq[0]))

/**
 * @brief  蜂鸣器任务
 *         - 默认：两短一长循环
 *         - 任务通知：恢复节奏 / 常响 / 关闭
 */
void BEEP_Task(void *argument)
{
    uint8_t index = 0U;
    uint32_t notify;
    uint8_t manual = 0U;   /* 1=手动接管 */

    (void)argument;

    for (;;)
    {
        TickType_t wait_ticks;

        if (!manual)
        {
            /* 自动节奏：按节拍表输出响/停 */
            if (s_seq[index].off)
            {
                BEEP_Off();
            }
            else
            {
                BEEP_On();
            }
            wait_ticks = pdMS_TO_TICKS(s_seq[index].ms);
            index = (uint8_t)((index + 1U) % SEQ_COUNT);
        }
        else
        {
            /* 手动模式：仅周期性检查通知，避免空转占满 CPU */
            wait_ticks = pdMS_TO_TICKS(50U);
        }

        /* 阻塞等待该节拍时长；收到控制通知会立即唤醒 */
        if (xTaskNotifyWait(0U, 0xFFFFFFFFU, &notify, wait_ticks) == pdTRUE)
        {
            switch (notify)
            {
                case CTRL_BEEP_PATTERN:
                    index = 0U;
                    manual = 0U;
                    break;

                case CTRL_BEEP_ON:
                    manual = 1U;
                    BEEP_On();
                    break;

                case CTRL_BEEP_OFF:
                    manual = 1U;
                    BEEP_Off();
                    break;

                default:
                    break;
            }
        }
    }
}
