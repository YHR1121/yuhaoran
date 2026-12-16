#include "bsp_dht11.h"
#include "bsp_delay.h"

/*
 * DHT11 单总线时序（依据奥松说明书）：
 *   主机起始：拉低 18~30ms，释放后 10~35us
 *   传感器响应：拉低约 83us，再拉高约 87us
 *   数据位：每位先 54us 低电平，再 26us(0) / 70us(1) 高电平
 *   一次 40bit：湿度高8 湿度低8 温度高8 温度低8 校验8（高位先传）
 */

/* 数据线方向切换：输出(推挽) / 输入(浮空) */
static void DHT11_IO_Out(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin   = DHT11_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStructure);
}

static void DHT11_IO_In(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin   = DHT11_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN_FLOATING;
    GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStructure);
}

#define DHT11_DATA_HIGH()   GPIO_SetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN)
#define DHT11_DATA_LOW()    GPIO_ResetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN)
#define DHT11_DATA_READ()   GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN)

void DHT11_Init(void)
{
    RCC_APB2PeriphClockCmd(DHT11_GPIO_CLK, ENABLE);

    DHT11_IO_Out();
    DHT11_DATA_HIGH();      /* 空闲保持高电平 */
    Delay_ms(1000);         /* DHT11 上电后需等待至少 1s 稳定（手册要求 2s 内不响应） */
}

/**
 * @brief  等待数据线被拉到指定电平，带超时保护
 * @param  level: 目标电平 0/1
 * @param  timeout_us: 超时时间（us）
 * @retval 1=等到；0=超时
 */
static uint8_t DHT11_WaitLevel(uint8_t level, uint32_t timeout_us)
{
    while (DHT11_DATA_READ() == level)
    {
        if (timeout_us-- == 0U)
        {
            return 0U;
        }
        Delay_us(1);
    }
    return 1U;
}

uint8_t DHT11_Read(uint8_t *temp, uint8_t *humi)
{
    uint8_t data[5] = {0U};
    uint8_t i, j;
    uint8_t result = DHT11_OK;

    /* DHT11 是严格的 us 级单总线时序，读取期间关闭中断，
       避免串口接收/按键等中断打断导致时序错乱。
       注意：关中断期间 SysTick 停止走时，故起始低电平用 Delay_us(20000) 延时。 */
    __disable_irq();

    /* ---- 1. 主机发送起始信号：拉低 20ms，释放 20us ---- */
    DHT11_IO_Out();
    DHT11_DATA_LOW();
    Delay_us(20000U);       /* 18~30ms 起始信号 */
    DHT11_DATA_HIGH();
    Delay_us(20U);

    /* ---- 2. 切换到输入，等待传感器响应 ---- */
    DHT11_IO_In();

    /* 等响应低电平（约 83us） */
    if (DHT11_DATA_READ() != 0U)
    {
        result = DHT11_ERR_TIMEOUT;
        goto dht11_exit;
    }
    if (DHT11_WaitLevel(0U, 100U) == 0U)   /* 低电平应在 ~83us 内结束 */
    {
        result = DHT11_ERR_TIMEOUT;
        goto dht11_exit;
    }
    /* 等响应高电平（约 87us）结束 */
    if (DHT11_WaitLevel(1U, 100U) == 0U)
    {
        result = DHT11_ERR_TIMEOUT;
        goto dht11_exit;
    }

    /* ---- 3. 读取 40bit 数据（高位先传） ---- */
    for (i = 0U; i < 5U; i++)
    {
        for (j = 0U; j < 8U; j++)
        {
            /* 每位开始的 54us 低电平：等它结束 */
            if (DHT11_WaitLevel(0U, 80U) == 0U)
            {
                result = DHT11_ERR_TIMEOUT;
                goto dht11_exit;
            }

            /* 高电平 26us=0 / 70us=1：延时 40us 后再采样判断 */
            Delay_us(40U);
            data[i] <<= 1;
            if (DHT11_DATA_READ() != 0U)
            {
                data[i] |= 1U;
            }

            /* 等本 bit 剩余高电平结束，进入下一位 */
            if (DHT11_WaitLevel(1U, 80U) == 0U)
            {
                result = DHT11_ERR_TIMEOUT;
                goto dht11_exit;
            }
        }
    }

    /* ---- 4. 校验和：前 4 字节之和 = 第 5 字节 ---- */
    if ((uint8_t)(data[0] + data[1] + data[2] + data[3]) != data[4])
    {
        result = DHT11_ERR_CHECKSUM;
        goto dht11_exit;
    }

    *humi = data[0];   /* 湿度整数 */
    *temp = data[2];   /* 温度整数（DHT11 分辨率为整数） */

dht11_exit:
    __enable_irq();
    return result;
}
