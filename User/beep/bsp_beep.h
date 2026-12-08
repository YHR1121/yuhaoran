#ifndef __BSP_BEEP_H
#define __BSP_BEEP_H

#include "stm32f10x.h"

/* ==================== Hardware connection (Guide board schematic) ====================
 * BEEP net -> jumper J20-J21 -> PA8 -> R9(1K) -> Q1(S8550, PNP) -> active buzzer
 * PNP transistor: PA8 LOW  -> Q1 on  -> buzzer SOUND
 *                 PA8 HIGH -> Q1 off -> buzzer MUTE
 * ==================================================================================== */
#define BEEP_GPIO_CLK    RCC_APB2Periph_GPIOA
#define BEEP_GPIO_PORT   GPIOA
#define BEEP_GPIO_PIN    GPIO_Pin_8

/* hardware layer (active LOW) */
#define BEEP_ON()     GPIO_ResetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)  /* PA8 = 0, sound */
#define BEEP_OFF()    GPIO_SetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)    /* PA8 = 1, mute  */

/**
  * @brief  Logic control: state = 1 -> sound, state = 0 -> mute
  * @note   This is the logic-level interface requested (1 on / 0 off).
  *         It reverses to the active-low hardware automatically.
  */
void BEEP_Set(uint8_t state);

/* Initialize buzzer GPIO (mute by default) */
void BEEP_Init(void);

/* Non-blocking state machine: short-short-long loop, call in main while(1) */
void BEEP_Process(void);

/* Mute immediately and reset the state machine */
void BEEP_Stop(void);

#endif /* __BSP_BEEP_H */
