#include "usart.h"

/* 野火指南者 USART1: TX=PA9, RX=PA10, 115200 8-N-1 */
#define USART1_GPIO_PORT     GPIOA
#define USART1_GPIO_CLK      RCC_APB2Periph_GPIOA
#define USART1_TX_PIN        GPIO_Pin_9
#define USART1_RX_PIN        GPIO_Pin_10

/* static 变量：中断里暂存收到的命令字符，主循环用 USART1_GetCmd() 原子取走 */
static volatile uint8_t s_cmd = USART_CMD_NONE;

void USART1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    /* USART1 挂在 APB2 上 */
    RCC_APB2PeriphClockCmd(USART1_GPIO_CLK | RCC_APB2Periph_USART1 | RCC_APB2Periph_AFIO, ENABLE);

    /* PA9  -> USART1_TX：复用推挽输出 */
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

    /* 使能接收中断（RXNE：接收寄存器非空） */
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel                   = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    USART_Cmd(USART1, ENABLE);
}

void USART1_SendByte(uint8_t byte)
{
    /* 等待发送寄存器空，再写入下一个字节 */
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET)
    {
    }
    USART_SendData(USART1, byte);
}

void USART1_SendString(const char *str)
{
    while (*str != '\0')
    {
        USART1_SendByte((uint8_t)*str++);
    }
}

/**
 * @brief  USART1 接收中断：收到什么就回显什么
 *         在串口助手下方输入框手动发送字符 -> 上方窗口会显示同样字符
 */
void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        uint8_t data = (uint8_t)USART_ReceiveData(USART1);  /* 读 DR 同时清 RXNE 标志 */

        USART1_SendByte(data);                              /* 原样回显 */

        /* 只接受 '0'~'4' 命令，存到 static 变量交给主循环处理 */
        if ((data >= '0') && (data <= '4'))
        {
            s_cmd = data;
        }
    }
}

uint8_t USART1_GetCmd(void)
{
    uint8_t cmd;

    __disable_irq();
    cmd   = s_cmd;
    s_cmd = USART_CMD_NONE;   /* 取走后清零，避免重复执行 */
    __enable_irq();

    return cmd;
}
