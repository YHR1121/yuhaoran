/**
 * @file    main.c
 * @brief   FreeRTOS 多任务版：七色灯 + 蜂鸣器 + 按键 + 串口 + DHT11
 *
 * 架构（对应 FreeRTOS 图）：
 *   5 个子任务：led_task / beep_task / key_task / uart_task / dht11_task
 *   同步机制：队列(Queue)、互斥量(Mutex)、任务通知(Task Notification)
 *   延时机制：vTaskDelay 阻塞式延时 + SysTick 节拍调度
 *
 * 底层驱动：
 *   bsp_delay.c/.h  - DWT 微秒/毫秒延时（不占用 SysTick）
 *   bsp_led.c/.h    - RGB LED（共阳 PB5红/PB0绿/PB1蓝）
 *   bsp_beep.c/.h   - 蜂鸣器（PA8 高电平响）
 *   bsp_exti.c/.h   - K1(PA0)/K2(PC13) 外部中断 -> 队列
 *   bsp_usart.c/.h  - USART1 115200 8-N-1，RXNE 中断 -> 队列
 *   bsp_dht11.c/.h  - DHT11 温湿度（PA7 单总线）
 *   app_config.c/.h - 队列/互斥量/任务创建
 *
 * 功能：
 *   七色灯：红→绿→蓝→红绿→红蓝→绿蓝→全亮，每步 500ms
 *   蜂鸣器：两短一长（150/150/150/150/600/1000ms）
 *   K1：七色灯从头重新运行；K2：蜂鸣器静音切换
 *   串口命令：1灯亮 2灯灭 3响 4灭 0全停
 *   DHT11：每 2 秒上报 Temp:xxC Humi:xx%
 */
#include "stm32f10x.h"
#include "bsp_delay.h"
#include "bsp_led.h"
#include "bsp_beep.h"
#include "bsp_exti.h"
#include "bsp_usart.h"
#include "bsp_dht11.h"
#include "app_config.h"

int main(void)
{
    /* SystemInit() 由启动文件在复位后自动调用，主频已配置为 72MHz */

    /* 中断优先级分组：4 位抢占优先级（FreeRTOS 要求） */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);

    Delay_Init();     /* DWT 延时初始化（SysTick 留给 FreeRTOS） */
    RGB_LED_Init();   /* RGB LED GPIO，默认全灭 */
    BEEP_Init();      /* 蜂鸣器 GPIO，默认关闭 */
    KEY_Init();       /* K1/K2 外部中断 -> 队列 */
    USART1_Init();    /* USART1 115200，接收中断 -> 队列 */
    DHT11_Init();     /* DHT11 数据脚 PA7，上电延时 1s 稳定 */

    /* 创建资源 + 5 个任务，并启动调度器（此后本函数不再返回） */
    APP_Init();

    /* 不会执行到这里 */
    while (1)
    {
    }
}
