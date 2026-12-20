#include "stm32f4xx.h"

#define DEBOUNCE_MS 50U

static volatile uint32_t tick_ms = 0;
static uint32_t last_press_tick;

int main(void)
{
    // 1. SysTick 타이머 설정 (1ms)
    SystemCoreClockUpdate();

    SysTick->LOAD = (SystemCoreClock / 1000U) - 1U;
    SysTick->VAL = 0U;

    NVIC_SetPriority(SysTick_IRQn, 15);

    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |
                    SysTick_CTRL_TICKINT_Msk |
                    SysTick_CTRL_ENABLE_Msk;

    // 2. GPIOA, GPIOC, SYSCFG 클럭 활성화
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    (void)RCC->AHB1ENR;
    (void)RCC->APB2ENR;

    // 3. LED(PA5) 출력 설정
    GPIOA->MODER &= ~(3U << 10);
    GPIOA->MODER |=  (1U << 10);
    GPIOA->OTYPER &= ~(1U << 5);
    GPIOA->PUPDR &= ~(3U << 10);
    GPIOA->OSPEEDR &= ~(3U << 10);
    GPIOA->ODR &= ~(1U << 5);

    // 4. 버튼(PC13) 입력 설정
    GPIOC->MODER &= ~(3U << 26);
    GPIOC->PUPDR &= ~(3U << 26);

    // 5. EXTI13에 PC13 연결
    SYSCFG->EXTICR[3] &= ~(0xFU << 4);
    SYSCFG->EXTICR[3] |=  (0x2U << 4);

    // 6. 하강 에지 설정
    EXTI->RTSR &= ~(1U << 13);
    EXTI->FTSR |=  (1U << 13);

    // 7. 인터럽트 플래그 제거
    EXTI->PR = (1U << 13);

    // 첫 번째 버튼 입력 허용
    last_press_tick = tick_ms - DEBOUNCE_MS;

    // 8. EXTI 및 NVIC 설정
    EXTI->IMR |= (1U << 13);

    NVIC_ClearPendingIRQ(EXTI15_10_IRQn);
    NVIC_SetPriority(EXTI15_10_IRQn, 5);
    NVIC_EnableIRQ(EXTI15_10_IRQn);

    while (1)
    {
    }
}

// 9. SysTick 인터럽트 처리
void SysTick_Handler(void)
{
    tick_ms++;
}

// 10. 버튼 인터럽트 처리
void EXTI15_10_IRQHandler(void)
{
    if (EXTI->PR & (1U << 13))
    {
        EXTI->PR = (1U << 13);

        uint32_t now = tick_ms;

        // 50ms 이상 경과한 입력만 처리
        if (now - last_press_tick >= DEBOUNCE_MS)
        {
            last_press_tick = now;
            GPIOA->ODR ^= (1U << 5);
        }
    }
}
