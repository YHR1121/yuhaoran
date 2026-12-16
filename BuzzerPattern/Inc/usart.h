#ifndef __USART_H
#define __USART_H

#include "stm32f10x.h"

/*
 * 野火 STM32F103 指南者：
 *   USART1  TX = PA9   RX = PA10
 *   波特率 115200，8 数据位，1 停止位，无校验（8-N-1）
 *
 * 功能：RXNE 接收中断，收到一个字节就原样回显到串口助手；
 *       主程序可用 USART1_SendString() 打印提示信息。
 */

void USART1_Init(void);
void USART1_SendByte(uint8_t byte);
void USART1_SendString(const char *str);

#endif /* __USART_H */
