#include "bsp_exti.h"
#include "app_config.h"

/* 野火指南者：K1 = PA0，K2 = PC13，按下为高电平 */
#define KEY1_GPIO_PORT      GPIOA
#define KEY1_GPIO_CLK       RCC_APB2Periph_GPIOA
#define KEY1_GPIO_PIN       GPIO_Pin_0
#define KEY1_EXTI_LINE      EXTI_Line0
#define KEY1_PORT_SOURCE    GPIO_PortSourceGPIOA
#define KEY1_PIN_SOURCE     GPIO_PinSource0

#define KEY2_GPIO_PORT      GPIOC
#define KEY2_GPIO_CLK       RCC_APB2Periph_GPIOC
#define KEY2_GPIO_PIN       GPIO_Pin_13
#define KEY2_EXTI_LINE      EXTI_Line13
#define KEY2_PORT_SOURCE    GPIO_PortSourceGPIOC
#define KEY2_PIN_SOURCE     GPIO_PinSource13

/* FreeRTOS 节拍消抖：20ms（用 xTaskGetTickCountFromISR） */
#define KEY_DEBOUNCE_TICKS  20U

static volatile TickType_t s_key1_tick = 0U;
static volatile TickType_t s_key2_tick = 0U;

void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB2PeriphClockCmd(KEY1_GPIO_CLK | KEY2_GPIO_CLK | RCC_APB2Periph_AFIO, ENABLE);

    /* 内部下拉：未按下为低，按下为高 */
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IPD;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_InitStructure.GPIO_Pin = KEY1_GPIO_PIN;
    GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = KEY2_GPIO_PIN;
    GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStructure);

    GPIO_EXTILineConfig(KEY1_PORT_SOURCE, KEY1_PIN_SOURCE);
    GPIO_EXTILineConfig(KEY2_PORT_SOURCE, KEY2_PIN_SOURCE);

    EXTI_ClearITPendingBit(KEY1_EXTI_LINE);
    EXTI_ClearITPendingBit(KEY2_EXTI_LINE);

    EXTI_InitStructure.EXTI_Line    = KEY1_EXTI_LINE | KEY2_EXTI_LINE;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    /* 抢占优先级 5：与 FreeRTOS API 兼容（>= configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY） */
    NVIC_InitStructure.NVIC_IRQChannel                   = EXTI0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel                   = EXTI15_10_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

/* K1 外部中断：把 K1 事件压入队列 */
void EXTI0_IRQHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    TickType_t now;

    if (EXTI_GetITStatus(KEY1_EXTI_LINE) != RESET)
    {
        EXTI_ClearITPendingBit(KEY1_EXTI_LINE);
        now = xTaskGetTickCountFromISR();

        if ((TickType_t)(now - s_key1_tick) >= KEY_DEBOUNCE_TICKS)
        {
            uint8_t evt = KEY_EVT_K1;
            s_key1_tick = now;
            if (g_keyQueue != NULL)
            {
                xQueueSendFromISR(g_keyQueue, &evt, &xHigherPriorityTaskWoken);
            }
        }
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/* K2 外部中断：把 K2 事件压入队列 */
void EXTI15_10_IRQHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    TickType_t now;

    if (EXTI_GetITStatus(KEY2_EXTI_LINE) != RESET)
    {
        EXTI_ClearITPendingBit(KEY2_EXTI_LINE);
        now = xTaskGetTickCountFromISR();

        if ((TickType_t)(now - s_key2_tick) >= KEY_DEBOUNCE_TICKS)
        {
            uint8_t evt = KEY_EVT_K2;
            s_key2_tick = now;
            if (g_keyQueue != NULL)
            {
                xQueueSendFromISR(g_keyQueue, &evt, &xHigherPriorityTaskWoken);
            }
        }
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}
