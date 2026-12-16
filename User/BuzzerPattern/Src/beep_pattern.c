#include "beep_pattern.h"
#include "beep.h"

/* 当前状态与剩余节拍数（每节拍 1ms，由 TIM2 中断递减） */
static BeepState        s_state      = BEEP_ST_IDLE;
static volatile uint16_t s_remain_ms = 0U;

/**
 * @brief  状态切换：装载该状态时长，并立即输出对应电平
 */
static void BeepPattern_Enter(BeepState next)
{
    uint16_t ms = 0U;

    switch (next)
    {
        case BEEP_ST_SHORT1_ON:
        case BEEP_ST_SHORT2_ON:
            ms = BEEP_SHORT_ON_MS;
            BEEP_On();
            break;

        case BEEP_ST_LONG_ON:
            ms = BEEP_LONG_ON_MS;
            BEEP_On();
            break;

        case BEEP_ST_SHORT1_OFF:
        case BEEP_ST_SHORT2_OFF:
            ms = BEEP_SHORT_OFF_MS;
            BEEP_Off();
            break;

        case BEEP_ST_LONG_OFF:
            ms = BEEP_LONG_OFF_MS;
            BEEP_Off();
            break;

        case BEEP_ST_IDLE:
        default:
            BEEP_Off();
            break;
    }

    s_state      = next;
    s_remain_ms  = ms;
}

void BeepPattern_Init(void)
{
    __disable_irq();
    /* 初始化完成后直接进入循环，从第一声短响开始 */
    BeepPattern_Enter(BEEP_ST_SHORT1_ON);
    __enable_irq();
}

void BeepPattern_Start(void)
{
    __disable_irq();
    BeepPattern_Enter(BEEP_ST_SHORT1_ON);
    __enable_irq();
}

void BeepPattern_Stop(void)
{
    __disable_irq();
    BeepPattern_Enter(BEEP_ST_IDLE);
    __enable_irq();
}

/**
 * @brief  1ms 节拍处理（在 TIM2 中断中调用）
 *
 * 时序：短响(150ms) -> 停(150ms) -> 短响(150ms) -> 停(150ms)
 *       -> 长响(600ms) -> 停(1000ms) -> 回到短响，周而复始
 */
void BeepPattern_Tick(void)
{
    if (s_remain_ms == 0U)
    {
        return;
    }

    s_remain_ms--;

    if (s_remain_ms == 0U)
    {
        switch (s_state)
        {
            case BEEP_ST_SHORT1_ON:
                BeepPattern_Enter(BEEP_ST_SHORT1_OFF);
                break;

            case BEEP_ST_SHORT1_OFF:
                BeepPattern_Enter(BEEP_ST_SHORT2_ON);
                break;

            case BEEP_ST_SHORT2_ON:
                BeepPattern_Enter(BEEP_ST_SHORT2_OFF);
                break;

            case BEEP_ST_SHORT2_OFF:
                BeepPattern_Enter(BEEP_ST_LONG_ON);
                break;

            case BEEP_ST_LONG_ON:
                BeepPattern_Enter(BEEP_ST_LONG_OFF);
                break;

            case BEEP_ST_LONG_OFF:
                BeepPattern_Enter(BEEP_ST_SHORT1_ON);
                break;

            case BEEP_ST_IDLE:
            default:
                /* 空闲状态不动作，等待 Start() */
                break;
        }
    }
}

BeepState BeepPattern_GetState(void)
{
    return s_state;
}
