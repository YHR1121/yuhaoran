#ifndef __UART_TASK_H
#define __UART_TASK_H

/* 串口任务：阻塞等待 g_uartQueue，解析 '0'~'4' 命令并下发控制 */
void UART_Task(void *argument);

#endif /* __UART_TASK_H */
