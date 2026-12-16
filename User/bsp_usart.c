#include "bsp_usart.h"
#include "app_config.h"

/* 野火指南者 USART1: TX=PA9, RX=PA10, 115200 8-N-1 */
#define USART1_GPIO_PORT     GPIOA
#define USART1_GPIO_CLK      RCC_APB2Periph_GPIOA
#define USART1_TX_PIN        GPIO_Pin_9
#define USART1_RX_PIN        GPIO_Pin_10

void USART1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB2PeriphClockCmd(USART1_GPIO_CLK | RCC_APB2Periph_USART1 | RCC_APB2Periph_AFIO, ENABLE);

    /* PA9 -> USART1_TX：复用推挽输出 */
    GPIO_InitStructure.GPIO_Pin   = USART1_TX_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(USART1_GPIO_PORT, &GPIO_InitStructure);

    /* PA10 -> USART1_RX：浮空输入 */
    GPIO_InitStructure.GPIO_Pin   = USART1_RX_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN_FLOATING;
    GPIO_Init(USART1_GPIO_PORT, &GPIO_InitStructure);

    USART_InitStructure.USART_BaudRate            = 115200;
    USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits            = USART_StopBits_1;
    USART_InitStructure.USART_Parity              = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART1, &USART_InitStructure);

    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    /* 抢占优先级设为 configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY，
       才能在 ISR 里安全调用 FreeRTOS 的 ...FromISR() API */
    NVIC_InitStructure.NVIC_IRQChannel                   = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    USART_Cmd(USART1, ENABLE);
}

/* 底层单字节发送（不加锁，供中断/加锁函数内部调用） */
void USART1_SendByte(uint8_t byte)
{
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET)
    {
    }
    USART_SendData(USART1, byte);
}

/* 线程安全的字符串发送：多任务打印不互相打断 */
void USART1_SendString(const char *str)
{
    if (g_uartMutex != NULL)
    {
        xSemaphoreTake(g_uartMutex, portMAX_DELAY);
    }

    while (*str != '\0')
    {
        USART1_SendByte((uint8_t)*str++);
    }

    if (g_uartMutex != NULL)
    {
        xSemaphoreGive(g_uartMutex);
    }
}

/**
 * @brief  USART1 接收中断：回显字节，并把字节压入队列交给 uart_task
 */
void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        uint8_t data = (uint8_t)USART_ReceiveData(USART1);   /* 读 DR 清标志 */
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;

        /* 只把字节交给队列，回显由 uart_task 在互斥量保护下发送，
           避免中断发送与任务的整行打印互相穿插 */
        if (g_uartQueue != NULL)
        {
            xQueueSendFromISR(g_uartQueue, &data, &xHigherPriorityTaskWoken);
        }

        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}
