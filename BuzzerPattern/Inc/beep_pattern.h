#ifndef __BEEP_PATTERN_H
#define __BEEP_PATTERN_H

#include "stm32f10x.h"

/* ===== 两短一长时序参数，单位：毫秒 ===== */
/* 短响 1 -> 停 -> 短响 2 -> 停 -> 长响 -> 停 -> 循环 */
#define BEEP_SHORT_ON_MS       150U
#define BEEP_SHORT_OFF_MS      150U
#define BEEP_LONG_ON_MS        600U
#define BEEP_LONG_OFF_MS       1000U

/* 状态机状态定义 */
typedef enum
{
    BEEP_ST_IDLE = 0,       /* 停止，蜂鸣器关闭 */
    BEEP_ST_SHORT1_ON,      /* 第一声短响 */
    BEEP_ST_SHORT1_OFF,     /* 短响后的间隔 */
    BEEP_ST_SHORT2_ON,      /* 第二声短响 */
    BEEP_ST_SHORT2_OFF,     /* 短响后的间隔 */
    BEEP_ST_LONG_ON,        /* 一声长响 */
    BEEP_ST_LONG_OFF        /* 长响后的间隔，结束后回到第一声短响 */
} BeepState;

void BeepPattern_Init(void);
void BeepPattern_Start(void);
void BeepPattern_Stop(void);

/**
 * @brief  状态机节拍函数，由 TIM2 的 1ms 中断调用
 * @note   主循环不再需要轮询蜂鸣器状态机
 */
void BeepPattern_Tick(void);

BeepState BeepPattern_GetState(void);

#endif /* __BEEP_PATTERN_H */
