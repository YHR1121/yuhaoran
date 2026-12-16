#include "delay.h"

/* SysTick 每 1ms 中断一次，这里累加毫秒计数 */
static volatile uint32_t s_tick_ms = 0;

void Delay_Init(void)
{
    /* SysTick_Config() 在 core_cm3.h 中定义，参数为 1ms 的节拍数 */
    if (SysTick_Config(SystemCoreClock / 1000U) != 0)
    {
        /* 配置失败（一般不会出现），停在这里方便调试 */
        while (1)
        {
        }
    }

    /* 滴答定时器优先级设为最低，不影响其它中断 */
    NVIC_SetPriority(SysTick_IRQn, 0x0F);
}

/**
 * @brief  SysTick 中断服务函数
 * @note   如果你的工程模板（如 system_stm32f10x.c 或其它文件）已经定义了
 *         SysTick_Handler，请删除那份，避免重复定义。
 */
void SysTick_Handler(void)
{
    s_tick_ms++;
}

uint32_t Delay_GetTicks(void)
{
    return s_tick_ms;
}

void Delay_ms(uint32_t ms)
{
    uint32_t start = s_tick_ms;

    /* 利用无符号减法天然处理 uint32 溢出回绕 */
    while ((s_tick_ms - start) < ms)
    {
    }
}

uint8_t Delay_IsElapsed(uint32_t start_ms, uint32_t ms)
{
    return (uint8_t)((s_tick_ms - start_ms) >= ms);
}
