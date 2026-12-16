#ifndef __BSP_DELAY_H
#define __BSP_DELAY_H

#include "stm32f10x.h"

/*
 * 延时模块（适配 FreeRTOS）
 * SysTick 已交给 FreeRTOS 作为系统节拍，本模块不再占用 SysTick，
 * 只用 Cortex-M3 的 DWT 周期计数器做 us/ms 延时，关中断期间仍可计时。
 */

/* 老版本 core_cm3.h 未定义 DWT/CoreDebug，这里做兼容定义 */
#ifndef DWT
typedef struct
{
    __IO uint32_t CTRL;      /* 0xE0001000 控制寄存器 */
    __IO uint32_t CYCCNT;    /* 0xE0001004 周期计数 */
    __IO uint32_t CPICNT;
    __IO uint32_t EXCCNT;
    __IO uint32_t SLEEPCNT;
    __IO uint32_t LSUCNT;
    __IO uint32_t FOLDCNT;
    __IO uint32_t PCSR;
} DWT_Type;
#define DWT    ((DWT_Type *)0xE0001000UL)
#endif

#ifndef CoreDebug
typedef struct
{
    __IO uint32_t DHCSR;
    __IO uint32_t DCRSR;
    __IO uint32_t DCRDR;
    __IO uint32_t DEMCR;     /* 0xE000EDFC */
} CoreDebug_Type;
#define CoreDebug  ((CoreDebug_Type *)0xE000EDF0UL)
#endif

void Delay_Init(void);
void Delay_us(uint32_t us);
void Delay_ms(uint32_t ms);

#endif /* __BSP_DELAY_H */
