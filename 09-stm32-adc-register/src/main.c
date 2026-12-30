#include "stm32f4xx.h"
#include <stdio.h>

void SysTick_Init(void);
void delay_ms(uint32_t ms);

void UART2_Init(void);
void UART_Print(const char *msg);

void ADC1_Init(void);
uint32_t ADC1_Read(void);

int main(void)
{
    SystemCoreClockUpdate();

    SysTick_Init();
    UART2_Init();
    ADC1_Init();

    uint32_t adc_value;
    uint32_t voltage_mv;
    char msg[100];

    UART_Print("ADC Register Ready\r\n");

    while (1)
    {
        // ADC 변환값 읽기
        adc_value = ADC1_Read();

        // 전압 계산
        voltage_mv = adc_value * 3300U / 4095U;

        // 출력 문자열 생성
        snprintf(
            msg, sizeof(msg),
            "ADC: %lu | Voltage: %lu mV\r\n",
            (unsigned long)adc_value,
            (unsigned long)voltage_mv
        );

        UART_Print(msg);

        delay_ms(1000);
    }
}

// ADC 초기화
void ADC1_Init(void)
{
    // ADC1 클럭 활성화
    RCC->APB2ENR |= (1U << 8);
    (void)RCC->APB2ENR;

    // 12비트 해상도
    ADC1->CR1 = 0;

    // 단일 변환, 오른쪽 정렬
    ADC1->CR2 = 0;

    // ADC 클럭 4분주 및 내부 온도 센서 활성화
    ADC123_COMMON->CCR = (1U << 16) | (1U << 23);

    // Channel 18 샘플링 시간: 480사이클
    ADC1->SMPR1 = (7U << 24);

    // 변환 시퀀스 길이: 1개
    ADC1->SQR1 = 0;

    // 첫 번째 변환 채널: Channel 18
    ADC1->SQR3 = 18U;

    // ADC 활성화 (ADON)
    ADC1->CR2 |= (1U << 0);

    // ADC 및 센서 안정화 대기
    delay_ms(1);
}

// ADC 변환 및 결과 읽기
uint32_t ADC1_Read(void)
{
    // 소프트웨어 변환 시작 (SWSTART)
    ADC1->CR2 |= (1U << 30);

    // 변환 완료 대기 (EOC)
    while (!(ADC1->SR & (1U << 1)))
    {
    }

    // 변환 결과 반환
    return ADC1->DR;
}

// UART 초기화
void UART2_Init(void)
{
    // GPIOA 및 USART2 클럭 활성화
    RCC->AHB1ENR |= (1U << 0);
    RCC->APB1ENR |= (1U << 17);

    (void)RCC->AHB1ENR;
    (void)RCC->APB1ENR;

    // PA2, PA3를 Alternate Function 모드로 설정
    GPIOA->MODER &= ~((3U << 4) | (3U << 6));
    GPIOA->MODER |= (2U << 4) | (2U << 6);

    // PA2, PA3의 대체 기능을 AF7로 설정
    GPIOA->AFR[0] &= ~((15U << 8) | (15U << 12));
    GPIOA->AFR[0] |= (7U << 8) | (7U << 12);

    // USART2 설정
    USART2->CR1 = 0;
    USART2->CR2 = 0;
    USART2->CR3 = 0;

    // APB1 클럭 계산
    uint32_t ppre1 = (RCC->CFGR >> 10) & 7U;

    uint32_t pclk1 = SystemCoreClock;

    if (ppre1 >= 4U)
    {
        pclk1 >>= (ppre1 - 3U);
    }

    // Baud Rate: 115200
    USART2->BRR = (pclk1 + 57600U) / 115200U;

    // USART 활성화, 송신 및 수신 활성화
    USART2->CR1 |= (1U << 13)
                 | (1U << 3)
                 | (1U << 2);
}

// UART 문자열 출력
void UART_Print(const char *msg)
{
    while (*msg)
    {
        // 송신 데이터 레지스터가 빌 때까지 대기
        while (!(USART2->SR & (1U << 7)))
        {
        }

        USART2->DR = (uint8_t)*msg;
        msg++;
    }
}

// SysTick 초기화
void SysTick_Init(void)
{
    SysTick->LOAD = SystemCoreClock / 1000U - 1U;
    SysTick->VAL = 0;
    SysTick->CTRL = (1U << 2) | (1U << 0);
}

// ms 단위 지연 함수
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
