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
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    (void)RCC->APB1ENR;

    // 2. PA2, PA3: AF7 USART2; PA5: AF1 TIM2_CH1
    GPIOA->MODER &= ~((3U << 4) |
                      (3U << 6) |
                      (3U << 10));

    GPIOA->MODER |= ((2U << 4) |
                     (2U << 6) |
                     (2U << 10));

    GPIOA->AFR[0] &= ~((15U << 8) |
                       (15U << 12) |
                       (15U << 20));

    GPIOA->AFR[0] |= ((7U << 8) |
                      (7U << 12) |
                      (1U << 20));

    // 3. USART2, 115200 baud (PCLK1 = 16 MHz)
    USART2->CR1 = 0;
    USART2->CR2 = 0;
    USART2->CR3 = 0;
    USART2->BRR = 139;

    USART2->CR1 = USART_CR1_UE |
                  USART_CR1_TE |
                  USART_CR1_RE;

    // 4. TIM2 PWM (1 kHz with 16 MHz timer clock)
    TIM2->PSC = 15;
    TIM2->ARR = 999;
    TIM2->CCR1 = 0;

    // PWM mode 1 and CCR1 preload
    TIM2->CCMR1 = (6U << 4) | (1U << 3);
    TIM2->CCER = TIM_CCER_CC1E;
    TIM2->EGR = TIM_EGR_UG;
    TIM2->CR1 = TIM_CR1_CEN;

    UART_Send("UART + PWM READY\r\n");

    // 5. Receive a command and change CCR1
    while (1)
    {
        if (USART2->SR & USART_SR_RXNE)
        {
            uint8_t rx_data = USART2->DR;

            switch (rx_data)
            {
                case '0':
                    TIM2->CCR1 = 0;
                    UART_Send("Duty: 0%\r\n");
                    break;

                case '1':
                    TIM2->CCR1 = 250;
                    UART_Send("Duty: 25%\r\n");
                    break;

                case '2':
                    TIM2->CCR1 = 500;
                    UART_Send("Duty: 50%\r\n");
                    break;

                case '3':
                    TIM2->CCR1 = 750;
                    UART_Send("Duty: 75%\r\n");
                    break;

                case '4':
                    TIM2->CCR1 = 1000;
                    UART_Send("Duty: 100%\r\n");
                    break;
            }
        }
    }
}
