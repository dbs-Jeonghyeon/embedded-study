#include "stm32f4xx_hal.h"

#define DEBOUNCE_MS 50U

UART_HandleTypeDef huart2 = {0};

static uint32_t last_press_tick;
static volatile uint32_t press_count = 0;

// SysTick 인터럽트
void SysTick_Handler(void)
{
    HAL_IncTick();
}

// EXTI 인터럽트
void EXTI15_10_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_13);
}

// 버튼 인터럽트 콜백
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_13)
    {
        uint32_t now = HAL_GetTick();

        // 50ms 디바운싱
        if (now - last_press_tick >= DEBOUNCE_MS)
        {
            last_press_tick = now;

            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);

            press_count++;
        }
    }
}

int main(void)
{
    HAL_Init();

    // 1. 주변장치 클럭 활성화
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {0};

    // 2. LED(PA5) 설정
    gpio.Pin = GPIO_PIN_5;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOA, &gpio);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);

    // 3. 버튼(PC13) 인터럽트 설정
    gpio.Pin = GPIO_PIN_13;
    gpio.Mode = GPIO_MODE_IT_FALLING;
    gpio.Pull = GPIO_NOPULL;

    HAL_GPIO_Init(GPIOC, &gpio);

    // 4. UART GPIO 설정
    gpio.Pin = GPIO_PIN_2 | GPIO_PIN_3;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = GPIO_AF7_USART2;

    HAL_GPIO_Init(GPIOA, &gpio);

    // 5. USART2 설정
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;

    if (HAL_UART_Init(&huart2) != HAL_OK)
    {
        while (1) {}
    }

    // 6. 버튼 인터럽트 활성화
    last_press_tick = HAL_GetTick() - DEBOUNCE_MS;

    HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

    uint8_t message[] = "Button pressed!\r\n";
    uint32_t processed_count = 0;

    // 7. 버튼 입력이 발생하면 UART 송신
    while (1)
    {
        if (processed_count != press_count)
        {
            processed_count++;

            HAL_UART_Transmit(&huart2,
                              message,
                              sizeof(message) - 1,
                              100);
        }
    }
}
