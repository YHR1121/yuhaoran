#include "stm32f10x.h"
#include "bsp_systick.h"
#include "bsp_beep.h"

/**
  * @brief  Main program
  * @note   Buzzer on PA8 (active LOW, PNP S8550).
  *         BEEP_Set(1) -> sound, BEEP_Set(0) -> mute.
  *         BEEP_Process() plays short-short-long pattern in loop.
  */
int main(void)
{
    /* 1ms SysTick time base */
    SysTick_Init();

    /* buzzer GPIO init, mute by default */
    BEEP_Init();

    while (1)
    {
        /* non-blocking state machine: short - short - long */
        BEEP_Process();

        /* other tasks can be added here, no blocking delay */
    }
}

/*********************************************END OF FILE**********************/
