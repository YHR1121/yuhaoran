#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f10x.h"

/*
 * 接线（对照照片）：
 *   粉线  -> PA7 (JP4 的 A7 孔)  DATA
 *   绿线  -> GND (JP4 的 GND 孔)
 *   蓝线  -> 3V3 (JP4 的 3V3 孔)
 * 另请在 PA7 与 3V3 之间焊一个 4.7kΩ 上拉电阻（长线时尤其需要）。
 */
#define DHT11_GPIO_PORT   GPIOA
#define DHT11_GPIO_CLK    RCC_APB2Periph_GPIOA
#define DHT11_GPIO_PIN    GPIO_Pin_7

typedef struct
{
    uint8_t humi_int;    /* 湿度整数 */
    uint8_t humi_dec;    /* 湿度小数 */
    uint8_t temp_int;    /* 温度整数 */
    uint8_t temp_dec;    /* 温度小数 */
    uint8_t sign;        /* 0: 正温度, 1: 负温度 */
} DHT11_Data;

void    DHT11_Init(void);
uint8_t DHT11_Read(DHT11_Data *data);   /* 返回 0 表示成功，非 0 为错误码 */

#endif
