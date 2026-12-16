#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f10x.h"

/*
 * DHT11 温湿度传感器（奥松电子，单总线）
 *
 * ============ 按实际接线修改下面 3 个宏 ============
 * 当前接线（见照片）：数据线 SDA = PA7（JP4 排针 A7 那一行）
 *                    VCC = 3V3，GND = GND
 * 野火指南者板载 DHT11 座默认是 PE6；若你改插到那个座，把端口/引脚换成 GPIOE / GPIO_Pin_6。
 */
#define DHT11_GPIO_PORT      GPIOA
#define DHT11_GPIO_CLK       RCC_APB2Periph_GPIOA
#define DHT11_GPIO_PIN       GPIO_Pin_7
/* ================================================ */

/* 读取结果状态码 */
#define DHT11_OK            0U   /* 读取成功 */
#define DHT11_ERR_TIMEOUT   1U   /* 传感器无响应/超时 */
#define DHT11_ERR_CHECKSUM  2U   /* 校验和错误 */

/**
 * @brief  初始化 DHT11 数据脚（推挽输出，空闲为高）
 */
void DHT11_Init(void);

/**
 * @brief  读取一次温湿度
 * @param  temp: 输出温度整数值（摄氏度）
 * @param  humi: 输出湿度整数值（%RH）
 * @retval DHT11_OK 成功；其它见 DHT11_ERR_* 定义
 * @note   DHT11 采样周期 >= 2s，两次读取之间请间隔 2 秒以上
 */
uint8_t DHT11_Read(uint8_t *temp, uint8_t *humi);

#endif /* __DHT11_H */
