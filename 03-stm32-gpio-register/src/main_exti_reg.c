#include "stm32f4xx.h"

int main(void)
{
    // 1. GPIOA, GPIOC, SYSCFG 클럭 활성화
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    (void)RCC->AHB1ENR;
    (void)RCC->APB2ENR;

    // 2. LED(PA5) 출력 설정
    GPIOA->MODER &= ~(3U << 10);
    GPIOA->MODER |=  (1U << 10);
    GPIOA->OTYPER &= ~(1U << 5);
    GPIOA->PUPDR &= ~(3U << 10);
    GPIOA->OSPEEDR &= ~(3U << 10);

    GPIOA->ODR &= ~(1U << 5);

    // 3. 버튼(PC13) 입력 설정
    GPIOC->MODER &= ~(3U << 26);
    GPIOC->PUPDR &= ~(3U << 26);

    // 4. EXTI13에 PC13 연결
    SYSCFG->EXTICR[3] &= ~(0xFU << 4);
    SYSCFG->EXTICR[3] |=  (0x2U << 4);

    // 5. 하강 에지 인터럽트 설정
    EXTI->RTSR &= ~(1U << 13);
    EXTI->FTSR |=  (1U << 13);

    // 6. 기존 인터럽트 플래그 제거
    EXTI->PR = (1U << 13);

    // 7. EXTI13 인터럽트 허용
    EXTI->IMR |= (1U << 13);

    // 8. NVIC 설정
    NVIC_ClearPendingIRQ(EXTI15_10_IRQn);
    NVIC_SetPriority(EXTI15_10_IRQn, 5);
    NVIC_EnableIRQ(EXTI15_10_IRQn);

    while (1)
    {
    }
}

// 9. 인터럽트 처리 함수
void EXTI15_10_IRQHandler(void)
{
    if (EXTI->PR & (1U << 13))
    {
        // 인터럽트 플래그 제거
        EXTI->PR = (1U << 13);

        // LED 상태 반전
        GPIOA->ODR ^= (1U << 5);
    }
}
