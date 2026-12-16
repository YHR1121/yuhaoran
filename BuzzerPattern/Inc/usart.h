#ifndef __USART_H
#define __USART_H

#include "stm32f10x.h"

/*
 * 野火 STM32F103 指南者：
 *   USART1  TX = PA9   RX = PA10
 *   波特率 115200，8 数据位，1 停止位，无校验（8-N-1）
 *
 * 功能：RXNE 接收中断，收到一个字节就原样回显到串口助手；
 *       收到 '0'~'4' 时用 static 变量记录命令，主循环取走执行：
 *         '1' 灯亮   '2' 灯灭   '3' 蜂鸣器响   '4' 蜂鸣器灭   '0' 全部停掉
 */

/* 串口命令码（就是收到的字符本身） */
#define USART_CMD_NONE        0U
#define USART_CMD_ALL_STOP    '0'
#define USART_CMD_LED_ON      '1'
#define USART_CMD_LED_OFF     '2'
#define USART_CMD_BEEP_ON     '3'
#define USART_CMD_BEEP_OFF    '4'

void USART1_Init(void);
void USART1_SendByte(uint8_t byte);
void USART1_SendString(const char *str);
uint8_t USART1_GetCmd(void);   /* 取走命令，读后自动清零 */

#endif /* __USART_H */
