#include "dht11_task.h"
#include "app_config.h"
#include "bsp_dht11.h"
#include "bsp_usart.h"

/* 拼成完整字符串后一次发送，USART1_SendString 内部已加互斥量，
   保证整行输出不被其它任务打断（标准互斥量不可重入，切勿在外层再加锁） */
static void ReportDHT(uint8_t temp, uint8_t humi)
{
    char buf[32];
    uint8_t i = 0U;

    buf[i++] = 'T';
    buf[i++] = 'e';
    buf[i++] = 'm';
    buf[i++] = 'p';
    buf[i++] = ':';
    buf[i++] = (char)('0' + (temp / 10U));
    buf[i++] = (char)('0' + (temp % 10U));
    buf[i++] = 'C';
    buf[i++] = ' ';
    buf[i++] = 'H';
    buf[i++] = 'u';
    buf[i++] = 'm';
    buf[i++] = 'i';
    buf[i++] = ':';
    buf[i++] = (char)('0' + (humi / 10U));
    buf[i++] = (char)('0' + (humi % 10U));
    buf[i++] = '%';
    buf[i++] = '\r';
    buf[i++] = '\n';
    buf[i]   = '\0';

    USART1_SendString(buf);
}

/**
 * @brief  DHT11 任务（周期 2 秒）
 *         DHT11 单总线读取期间会关中断约 20ms，属于硬件时序要求，
 *         低优先级任务执行，对按键/串口响应影响有限。
 */
void DHT11_Task(void *argument)
{
    uint8_t temp = 0U;
    uint8_t humi = 0U;

    (void)argument;

    for (;;)
    {
        if (DHT11_Read(&temp, &humi) == DHT11_OK)
        {
            g_dhtData.temp = temp;
            g_dhtData.humi = humi;
            ReportDHT(temp, humi);
        }
        else
        {
            USART1_SendString("DHT11 read error\r\n");
        }

        vTaskDelay(pdMS_TO_TICKS(2000U));
    }
}
