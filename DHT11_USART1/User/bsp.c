#include "bsp.h"
#include "systick.h"

static uint8_t key1_last = 1, key1_stable = 1, key2_last = 1, key2_stable = 1;
static uint32_t key1_tick = 0, key2_tick = 0;

void BSP_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |
                           RCC_APB2Periph_GPIOB |
                           RCC_APB2Periph_GPIOC |
                           RCC_APB2Periph_GPIOE |
                           RCC_APB2Periph_AFIO, ENABLE);

    /* LED1/LED2 推挽输出，默认灭（高电平） */
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Pin = LED1_PIN | LED2_PIN;
    GPIO_Init(GPIOE, &GPIO_InitStructure);
    LED1_OFF();
    LED2_OFF();

    /* BEEP 推挽输出，默认关 */
    GPIO_InitStructure.GPIO_Pin = BEEP_PIN;
    GPIO_Init(BEEP_PORT, &GPIO_InitStructure);
    BEEP_OFF();

    /* KEY 上拉输入，按下为低 */
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = KEY1_PIN;
    GPIO_Init(KEY1_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = KEY2_PIN;
    GPIO_Init(KEY2_PORT, &GPIO_InitStructure);
}

/* 20ms 消抖 + 下降沿触发 */
uint8_t KEY1_Pressed(void)
{
    uint8_t cur = GPIO_ReadInputDataBit(KEY1_PORT, KEY1_PIN);
    if (cur != key1_last) { key1_last = cur; key1_tick = g_ms; }
    if ((g_ms - key1_tick > 20) && (cur != key1_stable))
    {
        key1_stable = cur;
        return (cur == 0) ? 1 : 0;
    }
    return 0;
}

uint8_t KEY2_Pressed(void)
{
    uint8_t cur = GPIO_ReadInputDataBit(KEY2_PORT, KEY2_PIN);
    if (cur != key2_last) { key2_last = cur; key2_tick = g_ms; }
    if ((g_ms - key2_tick > 20) && (cur != key2_stable))
    {
        key2_stable = cur;
        return (cur == 0) ? 1 : 0;
    }
    return 0;
}
