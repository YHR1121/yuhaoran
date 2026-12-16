#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f10x.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  初始化 SysTick，配置为 1ms 一次中断（滴答计时器）
 * @note   启动文件已调用 SystemInit()，SystemCoreClock 必须是实际主频
 */
void Delay_Init(void);

/**
 * @brief  毫秒级阻塞延时（简易场合用）
 */
void Delay_ms(uint32_t ms);

/**
 * @brief  获取当前 Systick 累计的毫秒数（uint32 溢出自动回绕）
 */
uint32_t Delay_GetTicks(void);

/**
 * @brief  非阻塞超时判断：从 start_ms 起是否已经过了 ms 毫秒
 * @retval 1 = 已超时；0 = 未到
 */
uint8_t Delay_IsElapsed(uint32_t start_ms, uint32_t ms);

#ifdef __cplusplus
}
#endif

#endif /* __DELAY_H */
