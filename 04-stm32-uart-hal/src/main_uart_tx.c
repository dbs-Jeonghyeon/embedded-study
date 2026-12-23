#include "stm32f4xx_hal.h"

// UART 설정 및 상태 관리 구조체
UART_HandleTypeDef huart2 = {0};

// SysTick 인터럽트 처리 함수
void SysTick_Handler(void)
{
    HAL_IncTick();
}

int main(void)
{
    // 1. HAL 초기화
    HAL_Init();

    // 2. GPIOA 및 USART2 클럭 활성화
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();

    // 3. UART 통신에 사용할 GPIO 핀 설정
    GPIO_InitTypeDef gpio = {0};

    gpio.Pin = GPIO_PIN_2 | GPIO_PIN_3;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = GPIO_AF7_USART2;

    HAL_GPIO_Init(GPIOA, &gpio);

    // 4. USART2 통신 설정
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;

    // 5. UART 초기화
    if (HAL_UART_Init(&huart2) != HAL_OK)
    {
        while (1) {}
    }

    uint8_t message[] = "Hello STM32!\r\n";

    // 6. 1초마다 문자열 전송
    while (1)
    {
        HAL_UART_Transmit(&huart2,
                          message,
                          sizeof(message) - 1,
                          100);

        HAL_Delay(1000);
    }
}
