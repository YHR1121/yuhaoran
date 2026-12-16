#include "beep_timer.h"
#include "beep_pattern.h"

#define BEEP_TIMER        TIM2
#define BEEP_TIMER_CLK    RCC_APB1Periph_TIM2

/* 72MHz / (7200 * 10) = 1kHz -> 每 1ms 中断一次 */
#define BEEP_TIMER_PSC    (7200U - 1U)
#define BEEP_TIMER_ARR    (10U - 1U)

void BeepTimer_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef        NVIC_InitStructure;

    RCC_APB1PeriphClockCmd(BEEP_TIMER_CLK, ENABLE);

    TIM_TimeBaseStructInit(&TIM_TimeBaseStructure);
    TIM_TimeBaseStructure.TIM_Prescaler     = BEEP_TIMER_PSC;
    TIM_TimeBaseStructure.TIM_CounterMode   = TIM_CounterMode_Up;
    TIM_TimeBaseStructure.TIM_Period        = BEEP_TIMER_ARR;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(BEEP_TIMER, &TIM_TimeBaseStructure);

    NVIC_InitStructure.NVIC_IRQChannel                   = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    TIM_ClearITPendingBit(BEEP_TIMER, TIM_IT_Update);
    TIM_ITConfig(BEEP_TIMER, TIM_IT_Update, ENABLE);
    TIM_Cmd(BEEP_TIMER, ENABLE);
}

/**
 * @brief  TIM2 更新中断服务函数：每 1ms 推进一次蜂鸣器状态机
 */
void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(BEEP_TIMER, TIM_IT_Update) != RESET)
    {
        TIM_ClearITPendingBit(BEEP_TIMER, TIM_IT_Update);
        BeepPattern_Tick();
    }
}
