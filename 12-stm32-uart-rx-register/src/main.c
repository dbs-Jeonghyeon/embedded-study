#include "stm32f446xx.h"

void UART_Send(const char *msg)
{
    while (*msg)
    {
        while (!(USART2->SR & USART_SR_TXE));
        USART2->DR = *msg++;
    }
}

int main(void)
{
    // 1. Peripheral clocks
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    (void)RCC->APB1ENR;

    // 2. PA5 output (LD2)
    GPIOA->MODER &= ~(3U << 10);
    GPIOA->MODER |=  (1U << 10);
    GPIOA->BSRR = (1U << 21);

    // 3. PA2 (TX), PA3 (RX), AF7
    GPIOA->MODER &= ~((3U << 4) | (3U << 6));
    GPIOA->MODER |=  ((2U << 4) | (2U << 6));

    GPIOA->AFR[0] &= ~((15U << 8) | (15U << 12));
    GPIOA->AFR[0] |=  ((7U << 8) | (7U << 12));

    // 4. USART2, 115200 baud (PCLK1 = 16 MHz)
    USART2->CR1 = 0;
    USART2->CR2 = 0;
    USART2->CR3 = 0;
    USART2->BRR = 139;

    USART2->CR1 = USART_CR1_UE |
                  USART_CR1_TE |
                  USART_CR1_RE;

    UART_Send("UART READY\r\n");

    // 5. Poll RXNE and control LED
    while (1)
    {
        if (USART2->SR & USART_SR_RXNE)
        {
            uint8_t rx_data = USART2->DR;

            if (rx_data == '1')
            {
                GPIOA->BSRR = (1U << 5);
                UART_Send("LED ON\r\n");
            }
            else if (rx_data == '0')
            {
                GPIOA->BSRR = (1U << 21);
                UART_Send("LED OFF\r\n");
            }
            else if (rx_data != '\r' && rx_data != '\n')
            {
                UART_Send("Invalid Command\r\n");
            }
        }
    }
}
