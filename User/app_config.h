#ifndef __APP_CONFIG_H
#define __APP_CONFIG_H

#include "stm32f10x.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

/*
 * app_config.c/.h —— 应用全局配置中心
 * 集中定义 5 个任务共享的队列、互斥量、任务句柄与优先级。
 * 对应图里的：队列(Queue)、信号量/互斥量(Mutex)、任务间通信。
 */

/* ---------- 队列句柄 ---------- */
extern QueueHandle_t g_uartQueue;   /* 串口接收字节 -> uart_task */
extern QueueHandle_t g_keyQueue;    /* 按键事件     -> key_task  */

/* ---------- 互斥量句柄 ---------- */
extern SemaphoreHandle_t g_uartMutex;  /* 保护串口打印，避免多任务交叉输出 */

/* ---------- 任务句柄 ---------- */
extern TaskHandle_t g_ledTaskHandle;
extern TaskHandle_t g_beepTaskHandle;
extern TaskHandle_t g_keyTaskHandle;
extern TaskHandle_t g_uartTaskHandle;
extern TaskHandle_t g_dht11TaskHandle;

/* ---------- 任务优先级（数值越大优先级越高）---------- */
#define TASK_PRIO_UART       4U
#define TASK_PRIO_KEY        3U
#define TASK_PRIO_DHT11      2U
#define TASK_PRIO_LED        2U
#define TASK_PRIO_BEEP       2U

/* ---------- 任务栈深度（单位：字）---------- */
#define TASK_STACK_UART      256U
#define TASK_STACK_KEY       256U
#define TASK_STACK_DHT11     256U
#define TASK_STACK_LED       256U
#define TASK_STACK_BEEP      256U

/* ---------- 按键事件（队列里传的字节）---------- */
#define KEY_EVT_K1           0x01U   /* K1：七色灯从头重新运行 */
#define KEY_EVT_K2           0x02U   /* K2：蜂鸣器静音/恢复切换 */

/* ---------- 控制消息类型（任务通知值）---------- */
/* led_task / beep_task 用任务通知接收控制命令 */
#define CTRL_RESTART         1U      /* 七色灯从红色重新循环 */
#define CTRL_LED_ON          2U      /* 三色全亮 */
#define CTRL_LED_OFF         3U      /* 全灭 */
#define CTRL_BEEP_PATTERN    4U      /* 恢复两短一长 */
#define CTRL_BEEP_ON         5U      /* 蜂鸣器常响 */
#define CTRL_BEEP_OFF        6U      /* 蜂鸣器关闭 */

/* ---------- 温湿度数据结构（dht11_task -> uart_task 共享）---------- */
typedef struct
{
    uint8_t temp;
    uint8_t humi;
} DHT_Data_t;

extern volatile DHT_Data_t g_dhtData;   /* 最新一次采样结果 */

/* ---------- 初始化 ---------- */
void APP_Init(void);   /* 创建队列/互斥量并启动 5 个任务 */

#endif /* __APP_CONFIG_H */
