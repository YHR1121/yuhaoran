/**
 * @file    main.c
 * @brief   STM32F10x 标准库：蜂鸣器两短一长 + RGB灯循环点亮示例
 *
 * 模块划分：
 *   delay.c/.h        - SysTick 滴答计时器（1ms 时基，供 RGB 状态机与按键消抖使用）
 *   beep.c/.h         - 蜂鸣器 GPIO 驱动（引脚/有效电平用宏配置）
 *   beep_pattern.c/.h - 蜂鸣器两短一长状态机（由中断节拍驱动）
 *   beep_timer.c/.h   - TIM2 1ms 更新中断，驱动蜂鸣器状态机
 *   rgb_led.c/.h      - RGB LED 驱动（引脚/有效电平用宏配置）
 *   rgb_pattern.c/.h  - RGB 点亮顺序状态机（主循环轮询）
 *   key.c/.h          - K1/K2 外部中断（EXTI），立即响应按键
 *   usart.c/.h        - USART1 串口 115200 8-N-1，RXNE 接收中断回显
 *   cmd.c/.h          - 串口命令处理：'1'灯亮 '2'灯灭 '3'响 '4'灭 '0'全停
 *
 * 硬件：野火 STM32F103 指南者
 *       蜂鸣器 = PA8（高电平响）；RGB = PB5(红)/PB0(绿)/PB1(蓝)，共阳低电平点亮。
 *       K1 = PA0（按下为高）；K2 = PC13（按下为高）。
 *       USART1: TX=PA9, RX=PA10。
 *       K1：七色灯立即从红色重新运行；K2：蜂鸣器静音/恢复切换。
 *       上电串口打印标题；手动发送的字符原样回显。
 *       串口命令：'1'灯亮  '2'灯灭  '3'蜂鸣器响  '4'蜂鸣器灭  '0'全部停掉。
 */
#include "stm32f10x.h"
#include "delay.h"
#include "beep.h"
#include "beep_pattern.h"
#include "beep_timer.h"
#include "rgb_led.h"
#include "rgb_pattern.h"
#include "key.h"
#include "usart.h"
#include "cmd.h"

int main(void)
{
    /* SystemInit() 由启动文件在复位后自动调用，主频已配置好 */

    Delay_Init();        /* SysTick 1ms 时基（供 RGB 状态机与按键消抖使用） */
    BEEP_Init();         /* 蜂鸣器 GPIO 初始化，默认关闭 */
    BeepPattern_Init();  /* 蜂鸣器状态机启动：两短一长 */
    BeepTimer_Init();    /* TIM2 1ms 中断启动，此后蜂鸣器由中断驱动 */
    RGB_LED_Init();      /* RGB LED GPIO 初始化，默认全灭 */
    RgbPattern_Init();   /* RGB 状态机启动：红→绿→蓝→红绿→红蓝→绿蓝→全亮 */
    KEY_Init();          /* K1/K2 外部中断，按键立即响应 */
    USART1_Init();       /* USART1 115200 8-N-1，接收中断回显 */
    CMD_Init();          /* 串口命令模块初始化 */

    /* 上电打印标题信息（与串口助手截图一致的格式） */
    USART1_SendString("\r\n=== Task06 USART1 RXNE interrupt echo ===\r\n");
    USART1_SendString("Baud 115200 8-N-1. Type a char, MCU echoes it back.\r\n");
    USART1_SendString("KEY1 toggles LED, KEY2 toggles BEEP (task5 kept).\r\n");
    USART1_SendString("Cmd: 1=LED on 2=LED off 3=BEEP on 4=BEEP off 0=all stop\r\n");

    while (1)
    {
        uint8_t events;

        /* 命令模块：未接管时推进七色灯，并执行收到的串口命令 */
        CMD_Process();

        events = KEY_GetEvents();

        if (events & KEY1_EVENT)
        {
            CMD_NotifyKey1();   /* 七色灯恢复自动循环并从“红”重新开始 */
        }

        if (events & KEY2_EVENT)
        {
            CMD_NotifyKey2();   /* 蜂鸣器静音 / 恢复 */
        }
    }
}
