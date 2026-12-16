#include "key_task.h"
#include "app_config.h"
#include "bsp_usart.h"

/**
 * @brief  按键任务（阻塞在队列上，事件驱动，不轮询）
 *         K1：通知 led_task 从红色重新循环
 *         K2：静音切换（读 beep_task 当前是否手动常响，简单翻转）
 */
void KEY_Task(void *argument)
{
    uint8_t evt;
    static uint8_t beep_muted = 0U;

    (void)argument;

    for (;;)
    {
        /* 队列阻塞等待：没按键时任务挂起，不占 CPU（对应图里的调度/阻塞态） */
        if (xQueueReceive(g_keyQueue, &evt, portMAX_DELAY) == pdTRUE)
        {
            if (evt & KEY_EVT_K1)
            {
                USART1_SendString("KEY1: restart RGB\r\n");
                if (g_ledTaskHandle != NULL)
                {
                    xTaskNotify(g_ledTaskHandle, CTRL_RESTART, eSetValueWithOverwrite);
                }
            }

            if (evt & KEY_EVT_K2)
            {
                beep_muted = (uint8_t)(!beep_muted);
                if (g_beepTaskHandle != NULL)
                {
                    if (beep_muted)
                    {
                        USART1_SendString("KEY2: BEEP mute\r\n");
                        xTaskNotify(g_beepTaskHandle, CTRL_BEEP_OFF, eSetValueWithOverwrite);
                    }
                    else
                    {
                        USART1_SendString("KEY2: BEEP on\r\n");
                        xTaskNotify(g_beepTaskHandle, CTRL_BEEP_PATTERN, eSetValueWithOverwrite);
                    }
                }
            }
        }
    }
}
