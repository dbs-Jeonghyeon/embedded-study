#include "stm32f4xx.h"
#include <stdio.h>

void SysTick_Init(void);
void delay_ms(uint32_t ms);

void UART2_Init(void);
void UART_Print(const char *msg);

void ADC1_Init(void);
uint32_t ADC1_Read(void);

void PWM_Init(void);
void PWM_SetDuty(uint32_t duty);

uint32_t Get_APB1_Clock(void);

int main(void)
{
    SystemCoreClockUpdate();

    SysTick_Init();
    UART2_Init();
    ADC1_Init();
    PWM_Init();

    // 최초 ADC 값을 기준값으로 저장
    uint32_t baseline = ADC1_Read();

    uint32_t adc_value;
    uint32_t voltage_mv;
    int32_t duty;

    char msg[120];

    UART_Print("ADC + PWM + UART Ready\r\n");

    while (1)
    {
        // 1. ADC 측정
        adc_value = ADC1_Read();

        // 2. 전압 계산
        voltage_mv = adc_value * 3300U / 4095U;

        // 3. ADC 값에 따라 듀티비 계산
        duty = 50 + ((int32_t)adc_value
                   - (int32_t)baseline) * 3;

        // 듀티비를 0~100%로 제한
        if (duty < 0)
            duty = 0;

        if (duty > 100)
            duty = 100;

        // 4. PWM 밝기 조절
        PWM_SetDuty((uint32_t)duty);

        // 5. UART 출력
        snprintf(
            msg, sizeof(msg),
            "ADC: %lu | Voltage: %lu mV | PWM: %ld%%\r\n",
            (unsigned long)adc_value,
            (unsigned long)voltage_mv,
            (long)duty
        );

        UART_Print(msg);

        delay_ms(500);
    }
}

// ==================================================
// ADC 초기화
// ==================================================
void ADC1_Init(void)
{
    RCC->APB2ENR |= (1U << 8);
    (void)RCC->APB2ENR;

    ADC1->CR1 = 0;
    ADC1->CR2 = 0;

    ADC123_COMMON->CCR = (1U << 16) | (1U << 23);

    ADC1->SMPR1 = (7U << 24);

    ADC1->SQR1 = 0;
    ADC1->SQR3 = 18U;

    ADC1->CR2 |= (1U << 0);

    delay_ms(1);
}

// ADC 값 읽기
uint32_t ADC1_Read(void)
{
    ADC1->CR2 |= (1U << 30);

    while (!(ADC1->SR & (1U << 1)))
    {
    }

    return ADC1->DR;
}

// ==================================================
// PWM 초기화
// ==================================================
void PWM_Init(void)
{
    // GPIOA, TIM2 클럭 활성화
    RCC->AHB1ENR |= (1U << 0);
    RCC->APB1ENR |= (1U << 0);

    (void)RCC->AHB1ENR;
    (void)RCC->APB1ENR;

    // PA5: Alternate Function 모드
    GPIOA->MODER &= ~(3U << 10);
    GPIOA->MODER |= (2U << 10);

    // PA5: AF1 (TIM2_CH1)
    GPIOA->AFR[0] &= ~(15U << 20);
    GPIOA->AFR[0] |= (1U << 20);

    // TIM2 클럭 계산
    uint32_t timer_clock = Get_APB1_Clock();

    if (((RCC->CFGR >> 10) & 7U) >= 4U)
        timer_clock *= 2U;

    TIM2->CR1 = 0;

    // 타이머 카운터 주파수: 1MHz
    TIM2->PSC = timer_clock / 1000000U - 1U;

    // PWM 주파수: 1kHz
    TIM2->ARR = 999U;

    // 초기 듀티비: 50%
    TIM2->CCR1 = 500U;

    // PWM Mode 1 및 Preload 활성화
    TIM2->CCMR1 = (6U << 4) | (1U << 3);

    // Channel 1 출력 활성화
    TIM2->CCER = (1U << 0);

    // ARR Preload 활성화
    TIM2->CR1 |= (1U << 7);

    // 설정값 즉시 반영
    TIM2->EGR = (1U << 0);

    // 타이머 시작
    TIM2->CR1 |= (1U << 0);
}

// PWM 듀티비 변경
void PWM_SetDuty(uint32_t duty)
{
    TIM2->CCR1 = (TIM2->ARR + 1U) * duty / 100U;
}

// ==================================================
// UART 초기화
// ==================================================
void UART2_Init(void)
{
    RCC->AHB1ENR |= (1U << 0);
    RCC->APB1ENR |= (1U << 17);

    (void)RCC->AHB1ENR;
    (void)RCC->APB1ENR;

    GPIOA->MODER &= ~((3U << 4) | (3U << 6));
    GPIOA->MODER |= (2U << 4) | (2U << 6);

    GPIOA->AFR[0] &= ~((15U << 8) | (15U << 12));
    GPIOA->AFR[0] |= (7U << 8) | (7U << 12);

    USART2->CR1 = 0;
    USART2->CR2 = 0;
    USART2->CR3 = 0;

    USART2->BRR =
        (Get_APB1_Clock() + 57600U) / 115200U;

    USART2->CR1 = (1U << 13)
                | (1U << 3)
                | (1U << 2);
}

// UART 문자열 출력
void UART_Print(const char *msg)
{
    while (*msg)
    {
        while (!(USART2->SR & (1U << 7)))
        {
        }

        USART2->DR = (uint8_t)*msg;
        msg++;
    }
}

// ==================================================
// APB1 클럭 계산
// ==================================================
uint32_t Get_APB1_Clock(void)
{
    uint32_t ppre1 = (RCC->CFGR >> 10) & 7U;
    uint32_t pclk1 = SystemCoreClock;

    if (ppre1 >= 4U)
        pclk1 >>= (ppre1 - 3U);

    return pclk1;
}

// ==================================================
// SysTick 시간 지연
// ==================================================
void SysTick_Init(void)
{
    SysTick->LOAD = SystemCoreClock / 1000U - 1U;
    SysTick->VAL = 0;
    SysTick->CTRL = (1U << 2) | (1U << 0);
}

void delay_ms(uint32_t ms)
{
    SysTick->VAL = 0;

    while (ms--)
    {
        while (!(SysTick->CTRL & (1U << 16)))
        {
        }
    }
}
