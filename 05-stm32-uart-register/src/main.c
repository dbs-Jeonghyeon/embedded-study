#include "stm32f446xx.h"

#define UART_BAUDRATE 115200U
#define PCLK1_FREQ 16000000U

static volatile uint32_t tick_ms = 0;

// 1. SysTick 인터럽트
void SysTick_Handler(void)
{
    tick_ms++;
}

// 2. 대기 함수
void delay_ms(uint32_t ms)
{
    uint32_t start = tick_ms;

    while (tick_ms - start < ms)
    {
    }
}

// 3. USART2 초기화
void uart_init(void)
{
    // GPIOA 및 USART2 클럭 활성화
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    (void)RCC->AHB1ENR;
    (void)RCC->APB1ENR;

    // PA2, PA3를 Alternate Function 모드로 설정
    GPIOA->MODER &= ~((3U << 4) | (3U << 6));
    GPIOA->MODER |=  ((2U << 4) | (2U << 6));

    // Push-Pull 설정
    GPIOA->OTYPER &= ~((1U << 2) | (1U << 3));

    // GPIO 출력 속도 설정
    GPIOA->OSPEEDR &= ~((3U << 4) | (3U << 6));
    GPIOA->OSPEEDR |=  ((2U << 4) | (2U << 6));

    // Pull-up / Pull-down 비활성화
    GPIOA->PUPDR &= ~((3U << 4) | (3U << 6));

    // PA2, PA3의 대체 기능을 AF7로 설정
    GPIOA->AFR[0] &= ~((0xFU << 8) | (0xFU << 12));
    GPIOA->AFR[0] |=  ((7U << 8) | (7U << 12));

    // USART 설정: 8N1, 16배 오버샘플링
    USART2->CR1 = 0;
    USART2->CR2 = 0;
    USART2->CR3 = 0;

    // Baud Rate 설정 (반올림)
    USART2->BRR = (PCLK1_FREQ + UART_BAUDRATE / 2U)
                  / UART_BAUDRATE;

    // 송신 및 수신 기능 활성화
    USART2->CR1 |= USART_CR1_TE | USART_CR1_RE;

    // USART2 활성화
    USART2->CR1 |= USART_CR1_UE;
}

// 4. 문자 한 개 송신
void uart_send_char(char ch)
{
    // 송신 데이터 레지스터가 빌 때까지 대기
    while (!(USART2->SR & USART_SR_TXE))
    {
    }

    // 송신 데이터 기록
    USART2->DR = (uint8_t)ch;
}

// 5. 문자열 송신
void uart_send_string(const char *str)
{
    while (*str != '\0')
    {
        uart_send_char(*str);
        str++;
    }

    // 마지막 문자까지 전송 완료 대기
    while (!(USART2->SR & USART_SR_TC))
    {
    }
}

int main(void)
{
    // 현재 코어 클럭 정보 갱신
    SystemCoreClockUpdate();

    // SysTick 1ms 주기 설정
    if (SysTick_Config(SystemCoreClock / 1000U) != 0U)
    {
        while (1) {}
    }

    // USART2 초기화
    uart_init();

    while (1)
    {
        uart_send_string("Hello Register UART!\r\n");

        delay_ms(1000);
    }
}
