#ifndef __RGB_PATTERN_H
#define __RGB_PATTERN_H

#include "stm32f10x.h"

/* ===== 每一步的点亮时长，单位 ms（可分别调整） ===== */
#define RGB_T_RED_MS           500U
#define RGB_T_GREEN_MS         500U
#define RGB_T_BLUE_MS          500U
#define RGB_T_RED_GREEN_MS     500U
#define RGB_T_RED_BLUE_MS      500U
#define RGB_T_GREEN_BLUE_MS    500U
#define RGB_T_ALL_MS           500U

/* 点亮顺序：红 → 绿 → 蓝 → 红绿 → 红蓝 → 绿蓝 → 红绿蓝 → 循环 */
typedef enum
{
    RGB_ST_RED = 0,
    RGB_ST_GREEN,
    RGB_ST_BLUE,
    RGB_ST_RED_GREEN,
    RGB_ST_RED_BLUE,
    RGB_ST_GREEN_BLUE,
    RGB_ST_ALL
} RgbPatternState;

void RgbPattern_Init(void);
void RgbPattern_Start(void);
void RgbPattern_Stop(void);
void RgbPattern_Process(void);
RgbPatternState RgbPattern_GetState(void);

#endif /* __RGB_PATTERN_H */
