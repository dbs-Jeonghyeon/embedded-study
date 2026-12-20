#include "stm32f4xx_hal.h"

#define DEBOUNCE_MS 50U

static uint32_t last_press_tick;

int main(void)
{
    HAL_Init();

    // 1. GPIO 클럭 활성화
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 2. LED(PA5) 출력 설정
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);

    // 3. 버튼(PC13) 인터럽트 설정
    GPIO_InitStruct.Pin = GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // 첫 번째 버튼 입력 허용
    last_press_tick = HAL_GetTick() - DEBOUNCE_MS;

    // 4. NVIC 설정
    HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

    while (1)
    {
    }
}

// 5. 인터럽트 처리 함수
void EXTI15_10_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_13);
}

// 6. 인터럽트 콜백 함수
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_13)
    {
        uint32_t now = HAL_GetTick();

        // 이전에 처리한 입력으로부터 50ms 이상 경과
        if (now - last_press_tick >= DEBOUNCE_MS)
        {
            last_press_tick = now;
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
        }
    }
}

// 7. HAL 시간 관리
void SysTick_Handler(void)
{
    HAL_IncTick();
}
