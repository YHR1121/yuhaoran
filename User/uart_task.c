#include "uart_task.h"
#include "app_config.h"
#include "bsp_usart.h"

/**
 * @brief  串口任务（队列驱动）
 *         收到字节后解析命令：
 *           '1' 灯全亮   '2' 灯灭   '3' 蜂鸣器响   '4' 蜂鸣器灭   '0' 全停
 *         用任务通知把控制命令发给 led_task / beep_task。
 */
void UART_Task(void *argument)
{
    uint8_t ch;

    (void)argument;

    /* 上电标题 */
    USART1_SendString("\r\n---- FreeRTOS 5 Tasks Demo ----\r\n");
    USART1_SendString("led/beep/key/uart/dht11 tasks running.\r\n");
    USART1_SendString("Cmd: 1=LED on 2=LED off 3=BEEP on 4=BEEP off 0=all stop\r\n");
    USART1_SendString("KEY1: restart RGB   KEY2: BEEP mute toggle\r\n");

    for (;;)
    {
        if (xQueueReceive(g_uartQueue, &ch, portMAX_DELAY) == pdTRUE)
        {
            char echo[2];

            /* 原样回显（在任务里发，走互斥量，整行输出不会被打断） */
            echo[0] = (char)ch;
            echo[1] = '\0';
            USART1_SendString(echo);

            switch (ch)
            {
                case USART_CMD_LED_ON:
                    USART1_SendString("[CMD] LED ON\r\n");
                    if (g_ledTaskHandle) xTaskNotify(g_ledTaskHandle, CTRL_LED_ON,   eSetValueWithOverwrite);
                    break;

                case USART_CMD_LED_OFF:
                    USART1_SendString("[CMD] LED OFF\r\n");
                    if (g_ledTaskHandle) xTaskNotify(g_ledTaskHandle, CTRL_LED_OFF,  eSetValueWithOverwrite);
                    break;

                case USART_CMD_BEEP_ON:
                    USART1_SendString("[CMD] BEEP ON\r\n");
                    if (g_beepTaskHandle) xTaskNotify(g_beepTaskHandle, CTRL_BEEP_ON,  eSetValueWithOverwrite);
                    break;

                case USART_CMD_BEEP_OFF:
                    USART1_SendString("[CMD] BEEP OFF\r\n");
                    if (g_beepTaskHandle) xTaskNotify(g_beepTaskHandle, CTRL_BEEP_OFF, eSetValueWithOverwrite);
                    break;

                case USART_CMD_ALL_STOP:
                    USART1_SendString("[CMD] ALL STOP\r\n");
                    if (g_ledTaskHandle)  xTaskNotify(g_ledTaskHandle,  CTRL_LED_OFF,    eSetValueWithOverwrite);
                    if (g_beepTaskHandle) xTaskNotify(g_beepTaskHandle, CTRL_BEEP_OFF,   eSetValueWithOverwrite);
                    break;

                default:
                    /* 其它字符已在中断里回显，这里不处理 */
                    break;
            }
        }
    }
}
