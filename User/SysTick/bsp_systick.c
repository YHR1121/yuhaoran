#include "bsp_systick.h"

/* millisecond counter, increased in SysTick interrupt */
static volatile uint32_t s_ticks = 0;

/**
  * @brief  Configure SysTick to generate an interrupt every 1ms
  */
void SysTick_Init(void)
{
    /* SystemCoreClock / 1000 -> 1ms */
    if (SysTick_Config(SystemCoreClock / 1000) != 0)
    {
        /* reload value out of range, stuck here */
        while (1);
    }
}

/**
  * @brief  Increased once per millisecond, called in SysTick_Handler
  */
void TimingDelay_Decrement(void)
{
    s_ticks++;
}

/**
  * @brief  Return the elapsed milliseconds since initialization
  */
uint32_t SysTick_GetTick(void)
{
    return s_ticks;
}

/**
  * @brief  Blocking delay in milliseconds (based on SysTick)
  * @param  ms  delay time in ms
  */
void Delay_ms(uint32_t ms)
{
    uint32_t start = s_ticks;
    while ((s_ticks - start) < ms)
    {
        /* wait, s_ticks is updated by interrupt */
    }
}
