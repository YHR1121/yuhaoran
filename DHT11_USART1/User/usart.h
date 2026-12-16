#ifndef __USART_H
#define __USART_H

#include "stm32f10x.h"

void USART1_Init(uint32_t baud);      /* PA9=TX, PA10=RX */
void USART1_SendByte(uint8_t byte);
void USART1_SendString(char *str);

#endif
