#include "stm32f10x_it.h"
#include "systick.h"
#include "usart.h"

void SysTick_Handler(void)
{
    g_ms++;
}

/* PC 发来的字符直接回显 */
void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        uint8_t data = (uint8_t)USART_ReceiveData(USART1);
        USART1_SendByte(data);
    }
}
