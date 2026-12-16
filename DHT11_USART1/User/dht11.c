#include "dht11.h"
#include "systick.h"

/* 单总线读写的 IO 方向切换 */
static void DHT11_IO_Out(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = DHT11_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStructure);
}

static void DHT11_IO_In(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = DHT11_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   /* 内部上拉，建议外部再并 4.7k */
    GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStructure);
}

#define DHT11_DQ_HIGH()  GPIO_SetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN)
#define DHT11_DQ_LOW()   GPIO_ResetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN)
#define DHT11_DQ_READ()  GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN)

void DHT11_Init(void)
{
    RCC_APB2PeriphClockCmd(DHT11_GPIO_CLK, ENABLE);
    DHT11_IO_Out();
    DHT11_DQ_HIGH();          /* 空闲时总线为高 */
}

/* 等待总线变成指定电平，带超时保护，返回 1 表示超时 */
static uint8_t DHT11_WaitLevel(uint8_t level, uint32_t timeout_us)
{
    uint32_t t = 0;
    while (DHT11_DQ_READ() != level)
    {
        delay_us(1);
        if (++t > timeout_us)
            return 1;
    }
    return 0;
}

/*
 * DHT11 读取流程（严格按奥松手册 5.3/5.4 节时序）：
 * 主机拉低 18~30ms -> 释放 10~35us -> 等待传感器 83us 低 + 87us 高应答
 * -> 连续读 40bit（每 bit：54us 低 + 24us 高=0 / 71us 高=1）-> 校验和
 */
uint8_t DHT11_Read(DHT11_Data *data)
{
    uint8_t buf[5] = {0};
    uint8_t i, j;

    /* 1. 主机起始信号 */
    DHT11_IO_Out();
    DHT11_DQ_LOW();
    delay_ms(20);             /* Tbe: 18~30ms */
    DHT11_DQ_HIGH();
    DHT11_IO_In();
    delay_us(30);             /* Tgo: 10~35us */

    /* 2. 应答信号：低 83us + 高 87us */
    if (DHT11_WaitLevel(0, 200)) return 1;
    if (DHT11_WaitLevel(1, 200)) return 2;
    if (DHT11_WaitLevel(0, 200)) return 3;   /* 第一个数据位的低电平 */

    /* 3. 读 40bit，高位先出 */
    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 8; j++)
        {
            if (DHT11_WaitLevel(1, 100)) return 4;  /* 等数据位高电平 */
            delay_us(40);                            /* >27us, <68us，避开位边界 */
            buf[i] <<= 1;
            if (DHT11_DQ_READ())
                buf[i] |= 1;
        }
    }

    /* 4. 释放总线 */
    DHT11_IO_Out();
    DHT11_DQ_HIGH();

    /* 5. 校验 */
    if ((uint8_t)(buf[0] + buf[1] + buf[2] + buf[3]) != buf[4])
        return 5;

    data->humi_int = buf[0];
    data->humi_dec = buf[1];
    data->temp_int = buf[2];
    data->temp_dec = buf[3] & 0x7F;
    data->sign = (buf[3] & 0x80) ? 1 : 0;
    return 0;
}
