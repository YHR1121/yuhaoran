#ifndef __BSP_USART_H
#define __BSP_USART_H

#include "stm32f10x.h"

/*
 * 野火 STM32F103 指南者：USART1 TX=PA9 RX=PA10，115200 8-N-1
 * RXNE 中断：收到字节后压入队列，由 uart_task 回显并解析命令。
 * 命令：'1'灯亮 '2'灯灭 '3'响 '4'灭 '0'全停
 */
#define USART_CMD_ALL_STOP    '0'
#define USART_CMD_LED_ON      '1'
#define USART_CMD_LED_OFF     '2'
#define USART_CMD_BEEP_ON     '3'
#define USART_CMD_BEEP_OFF    '4'

void USART1_Init(void);
void USART1_SendByte(uint8_t byte);
void USART1_SendString(const char *str);   /* 线程安全（内部加互斥量） */

#endif /* __BSP_USART_H */
