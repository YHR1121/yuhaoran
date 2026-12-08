#include "bsp_beep.h"
#include "bsp_systick.h"

/* ============ Timing of "short-short-long" pattern, unit: ms ============ */
#define BEEP_T_SHORT   100U     /* short beep duration */
#define BEEP_T_GAP     100U     /* gap between beeps */
#define BEEP_T_LONG    300U     /* long beep duration */
#define BEEP_T_END     500U     /* pause after one whole pattern */
/* ====================================================================== */

/* state machine states: short1 - gap - short2 - gap - long - pause - repeat */
typedef enum
{
    BEEP_ST_IDLE = 0,
    BEEP_ST_SHORT1_ON,
    BEEP_ST_GAP1,
    BEEP_ST_SHORT2_ON,
    BEEP_ST_GAP2,
    BEEP_ST_LONG_ON,
    BEEP_ST_END_GAP
} BeepState;

static BeepState s_state = BEEP_ST_IDLE;
static uint32_t  s_tick_start = 0;

/**
  * @brief  Logic control: 1 -> sound, 0 -> mute
  */
void BEEP_Set(uint8_t state)
{
    if (state)
    {
        BEEP_ON();     /* logic 1 -> PA8 low -> sound */
    }
    else
    {
        BEEP_OFF();    /* logic 0 -> PA8 high -> mute */
    }
}

/**
  * @brief  Initialize buzzer GPIO, mute by default
  */
void BEEP_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(BEEP_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = BEEP_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;   /* push-pull */
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(BEEP_GPIO_PORT, &GPIO_InitStructure);

    BEEP_Set(0);   /* mute */
    s_state      = BEEP_ST_IDLE;
    s_tick_start = SysTick_GetTick();
}

/**
  * @brief  Non-blocking state machine, call periodically in main loop
  * @note   Pattern: short - short - long, then pause, then repeat.
  *         Timing is based on SysTick_GetTick(), no delay() blocking.
  */
void BEEP_Process(void)
{
    uint32_t now     = SysTick_GetTick();
    uint32_t elapsed = now - s_tick_start;   /* uint32 wrap-around safe */

    switch (s_state)
    {
        case BEEP_ST_IDLE:
            BEEP_Set(1);
            s_state      = BEEP_ST_SHORT1_ON;
            s_tick_start = now;
            break;

        case BEEP_ST_SHORT1_ON:
            if (elapsed >= BEEP_T_SHORT)
            {
                BEEP_Set(0);
                s_state      = BEEP_ST_GAP1;
                s_tick_start = now;
            }
            break;

        case BEEP_ST_GAP1:
            if (elapsed >= BEEP_T_GAP)
            {
                BEEP_Set(1);
                s_state      = BEEP_ST_SHORT2_ON;
                s_tick_start = now;
            }
            break;

        case BEEP_ST_SHORT2_ON:
            if (elapsed >= BEEP_T_SHORT)
            {
                BEEP_Set(0);
                s_state      = BEEP_ST_GAP2;
                s_tick_start = now;
            }
            break;

        case BEEP_ST_GAP2:
            if (elapsed >= BEEP_T_GAP)
            {
                BEEP_Set(1);
                s_state      = BEEP_ST_LONG_ON;
                s_tick_start = now;
            }
            break;

        case BEEP_ST_LONG_ON:
            if (elapsed >= BEEP_T_LONG)
            {
                BEEP_Set(0);
                s_state      = BEEP_ST_END_GAP;
                s_tick_start = now;
            }
            break;

        case BEEP_ST_END_GAP:
            if (elapsed >= BEEP_T_END)
            {
                s_state      = BEEP_ST_IDLE;   /* repeat the pattern */
                s_tick_start = now;
            }
            break;

        default:
            s_state = BEEP_ST_IDLE;
            break;
    }
}

/**
  * @brief  Mute immediately and reset state machine
  */
void BEEP_Stop(void)
{
    BEEP_Set(0);
    s_state      = BEEP_ST_IDLE;
    s_tick_start = SysTick_GetTick();
}
