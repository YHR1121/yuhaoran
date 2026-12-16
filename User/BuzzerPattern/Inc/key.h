#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"

/* 按键事件位（读取后自动清除） */
#define KEY1_EVENT          0x01U   /* K1 / PA0：七色灯从头重新运行 */
#define KEY2_EVENT          0x02U   /* K2 / PC13：蜂鸣器静音/恢复切换 */

void KEY_Init(void);

/**
 * @brief  取出并清除按键事件（主循环调用）
 * @retval 事件位组合，可为 KEY1_EVENT / KEY2_EVENT 的按位或
 */
uint8_t KEY_GetEvents(void);

#endif /* __KEY_H */
