#include "bsp_delay.h"

/**
 * @brief  使能 DWT 周期计数器（不占用 SysTick，SysTick 归 FreeRTOS 用）
 */
void Delay_Init(void)
{
    CoreDebug->DEMCR |= (1UL << 24);   /* TRCENA */
    DWT->CYCCNT = 0U;
    DWT->CTRL   |= (1UL << 0);         /* CYCCNTENA */
}

/**
 * @brief  微秒延时（基于 DWT，精度高，关中断也能计时）
 */
void Delay_us(uint32_t us)
{
    uint32_t ticks = us * (SystemCoreClock / 1000000U);
    uint32_t start = DWT->CYCCNT;
    while ((DWT->CYCCNT - start) < ticks)
    {
    }
}

/**
 * @brief  毫秒延时（纯循环，不依赖 SysTick 中断计数）
 */
void Delay_ms(uint32_t ms)
{
    while (ms--)
    {
        Delay_us(1000U);
    }
}
