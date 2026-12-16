#ifndef __CMD_H
#define __CMD_H

#include "stm32f10x.h"

/*
 * 串口命令处理模块
 *   通过 USART1 收到的字符命令控制 RGB 灯与蜂鸣器：
 *     '1' 灯亮   '2' 灯灭   '3' 蜂鸣器响
 *     '4' 蜂鸣器灭   '0' 全部停掉
 *
 * 命令字符的定义在 usart.h 的 USART_CMD_* 宏里。
 */

void CMD_Init(void);
void CMD_Process(void);

/* 按键事件通知：让命令模块解除对应设备的“手动接管”，交还自动状态机 */
void CMD_NotifyKey1(void);
void CMD_NotifyKey2(void);

#endif /* __CMD_H */
