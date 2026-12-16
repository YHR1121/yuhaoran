#include "stm32f10x.h"
#include <stdio.h>
#include "systick.h"
#include "usart.h"
#include "dht11.h"
#include "bsp.h"

/*
 * Task08  DHT11 -> USART1 -> PC
 * ---------------------------------------------------------------
 * 硬件：野火霸道 STM32F103ZET6
 *   DHT11 粉线(数据) = PA7 / JP4-A7，绿线 = GND，蓝线 = 3V3
 *   USART1 TX=PA9, RX=PA10 -> 板载 USB 转串口
 * 功能：
 *   上电 2 秒后每 2 秒读一次 DHT11，并printf到串口助手（115200,8-N-1）
 *   KEY1 切换 LED1，KEY2 切换蜂鸣器；PC 发送字符原样回显
 */
int main(void)
{
    DHT11_Data dht;
    uint8_t err;
    uint32_t last_sample;

    SysTick_Init();          /* 1ms 时基 + us 延时 */
    USART1_Init(115200);     /* 115200 8-N-1 */
    BSP_Init();              /* LED / BEEP / KEY */
    DHT11_Init();            /* PA7 初始化为空闲高 */

    printf("\r\n---- Task08 DHT11 -> USART1 -> PC (SysTick timing) ----\r\n");
    printf("Baud 115200 8-N-1. Sampling DHT11 every 2 seconds.\r\n");
    printf("KEY1 toggles LED, KEY2 toggles BEEP. Type a char to echo.\r\n\r\n");

    delay_ms(2000);          /* 等待 DHT11 上电初始化（手册要求 >=2s） */
    last_sample = g_ms;

    while (1)
    {
        /* 按键处理（非阻塞） */
        if (KEY1_Pressed())
            LED1_TOGGLE();
        if (KEY2_Pressed())
            BEEP_TOGGLE();

        /* 每 2 秒采样并上传一次 */
        if (g_ms - last_sample >= 2000)
        {
            last_sample = g_ms;
            err = DHT11_Read(&dht);
            if (err == 0)
            {
                if (dht.sign)
                    printf("Temp:-%dC  Humi:%d%%\r\n", dht.temp_int, dht.humi_int);
                else
                    printf("Temp:%dC  Humi:%d%%\r\n", dht.temp_int, dht.humi_int);
            }
            else
            {
                printf("DHT11 read error (code %d), retry...\r\n", err);
            }
        }
    }
}
