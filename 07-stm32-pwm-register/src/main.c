#include "stm32f446xx.h"

volatile uint32_t ms_ticks = 0;

// SysTick 인터럽트 처리
void SysTick_Handler(void)
{
    ms_ticks++;
}

// 시간 지연 함수
void delay_ms(uint32_t ms)
{
    uint32_t start = ms_ticks;

    while ((ms_ticks - start) < ms)
    {
    }
}

int main(void)
{
    // 1. SysTick 설정 (1ms)
    SystemCoreClockUpdate();
    SysTick_Config(SystemCoreClock / 1000U);

    // 2. GPIOA와 TIM2 클럭 활성화
    RCC->AHB1ENR |= (1U << 0);
    RCC->APB1ENR |= (1U << 0);

    (void)RCC->AHB1ENR;
    (void)RCC->APB1ENR;

    // 3. PA5 Alternate Function 설정
    GPIOA->MODER &= ~(3U << 10);
    GPIOA->MODER |=  (2U << 10);

    GPIOA->OTYPER &= ~(1U << 5);
    GPIOA->OSPEEDR &= ~(3U << 10);
    GPIOA->PUPDR &= ~(3U << 10);

    // PA5를 AF1(TIM2)로 설정
    GPIOA->AFR[0] &= ~(15U << 20);
    GPIOA->AFR[0] |=  (1U << 20);

    // 4. TIM2 기본 설정
    TIM2->CR1 = 0;
    TIM2->PSC = 15;
    TIM2->ARR = 999;
    TIM2->CCR1 = 0;
    TIM2->CNT = 0;

    // 5. PWM Mode 1 설정
    TIM2->CCMR1 = (6U << 4) | (1U << 3);

    // Channel 1 출력 활성화
    TIM2->CCER = (1U << 0);

    // ARR Preload 활성화
    TIM2->CR1 |= (1U << 7);

    // 설정값 적용
    TIM2->EGR = (1U << 0);
    TIM2->SR = 0;

    // 6. Timer 시작
    TIM2->CR1 |= (1U << 0);

    // 7. LED 밝기 조절
    while (1)
    {
        // 점점 밝아짐
        for (int duty = 0; duty <= 1000; duty += 10)
        {
            TIM2->CCR1 = duty;

            delay_ms(10);
        }

        // 점점 어두워짐
        for (int duty = 1000; duty >= 0; duty -= 10)
        {
            TIM2->CCR1 = duty;

            delay_ms(10);
        }
    }
}
