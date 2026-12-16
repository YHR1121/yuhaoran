#include "systick.h"

volatile uint32_t g_ms = 0;

/*
 * SysTick 以 HCLK (72MHz) 为时钟，每 1ms 中断一次。
 * delay_us() 通过读取 SysTick->VAL 实现，不占用中断资源。
 */
void SysTick_Init(void)
{
    SysTick_Config(SystemCoreClock / 1000);   /* 1ms */
    NVIC_SetPriority(SysTick_IRQn, 0x0F);     /* 最低优先级，避免影响串口接收 */
}

void delay_us(uint32_t nus)
{
    uint32_t ticks;
    uint32_t told, tnow, tcnt = 0;
    uint32_t reload = SysTick->LOAD;

    ticks = nus * (SystemCoreClock / 1000000); /* 72MHz -> 72 ticks/us */
    told = SysTick->VAL;

    while (1)
    {
        tnow = SysTick->VAL;
        if (tnow != told)
        {
            if (tnow < told)
                tcnt += told - tnow;
            else
                tcnt += reload - tnow + told;
            told = tnow;
            if (tcnt >= ticks)
                break;
        }
    }
}

void delay_ms(uint32_t nms)
{
    while (nms--)
        delay_us(1000);
}
