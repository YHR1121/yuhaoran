#include "app_config.h"

#include "led_task.h"
#include "beep_task.h"
#include "key_task.h"
#include "uart_task.h"
#include "dht11_task.h"

/* ---------- 全局句柄定义 ---------- */
QueueHandle_t      g_uartQueue   = NULL;
QueueHandle_t      g_keyQueue    = NULL;
SemaphoreHandle_t  g_uartMutex   = NULL;

TaskHandle_t       g_ledTaskHandle   = NULL;
TaskHandle_t       g_beepTaskHandle  = NULL;
TaskHandle_t       g_keyTaskHandle   = NULL;
TaskHandle_t       g_uartTaskHandle  = NULL;
TaskHandle_t       g_dht11TaskHandle = NULL;

volatile DHT_Data_t g_dhtData = { 0U, 0U };

/**
 * @brief  创建通信资源 + 5 个任务，随后启动调度器
 * @note   本函数调用后不再返回（调度器接管）
 */
void APP_Init(void)
{
    /* 队列：串口字节队列、按键事件队列 */
    g_uartQueue = xQueueCreate(16U, sizeof(uint8_t));
    g_keyQueue  = xQueueCreate(8U,  sizeof(uint8_t));

    /* 互斥量：保护串口打印 */
    g_uartMutex = xSemaphoreCreateMutex();

    /* 5 个子任务 */
    xTaskCreate(UART_Task,  "UART",  TASK_STACK_UART,  NULL, TASK_PRIO_UART,  &g_uartTaskHandle);
    xTaskCreate(KEY_Task,   "KEY",   TASK_STACK_KEY,   NULL, TASK_PRIO_KEY,   &g_keyTaskHandle);
    xTaskCreate(LED_Task,   "LED",   TASK_STACK_LED,   NULL, TASK_PRIO_LED,   &g_ledTaskHandle);
    xTaskCreate(BEEP_Task,  "BEEP",  TASK_STACK_BEEP,  NULL, TASK_PRIO_BEEP,  &g_beepTaskHandle);
    xTaskCreate(DHT11_Task, "DHT11", TASK_STACK_DHT11, NULL, TASK_PRIO_DHT11, &g_dht11TaskHandle);

    /* 启动调度器：从此刻起 5 个任务由内核调度运行 */
    vTaskStartScheduler();

    /* 正常不会执行到这里（堆空间不足导致调度器启动失败时才会走到） */
    for (;;)
    {
    }
}
