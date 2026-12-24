#include "stm32f4xx_hal.h"

TIM_HandleTypeDef htim2;

// SysTick 인터럽트 처리
void SysTick_Handler(void)
{
    HAL_IncTick();
}

int main(void)
{
    HAL_Init();

    // 1. 클럭 활성화
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_TIM2_CLK_ENABLE();

    // 2. GPIO 설정
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF1_TIM2;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 3. Timer 설정
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 15;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 999;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;

    HAL_TIM_PWM_Init(&htim2);

    // 4. PWM 설정
    TIM_OC_InitTypeDef sConfigOC = {0};

    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;

    HAL_TIM_PWM_ConfigChannel(
        &htim2, &sConfigOC, TIM_CHANNEL_1
    );

    // 5. PWM 시작
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);

    // 6. LED 밝기 조절
    while (1)
    {
        // 점점 밝아짐
        for (int duty = 0; duty <= 1000; duty += 10)
        {
            __HAL_TIM_SET_COMPARE(
                &htim2, TIM_CHANNEL_1, duty
            );

            HAL_Delay(10);
        }

        // 점점 어두워짐
        for (int duty = 1000; duty >= 0; duty -= 10)
        {
            __HAL_TIM_SET_COMPARE(
                &htim2, TIM_CHANNEL_1, duty
            );

            HAL_Delay(10);
        }
    }
}
