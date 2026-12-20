/*
 * 날짜: 2026-12-17
 * f446_pio_reg: 레지스터 직접 제어로 PA5(보드 LED) 깜빡임 (HAL 없음)
 * 실험 결과: 보드에 업로드 후 LD2가 깜빡이는 것을 확인함
 */
#include <stdint.h>  // uint32_t 같은 고정 크기 정수형 사용

// RCC의 AHB1ENR 레지스터: 주소 = RCC 기준 주소 0x40023800 + 오프셋 0x30
#define RCC_AHB1ENR (*(volatile uint32_t *)(0x40023800UL + 0x30UL))
// GPIOA의 MODER 레지스터: 주소 = GPIOA 기준 주소 0x40020000 + 오프셋 0x00
#define GPIOA_MODER (*(volatile uint32_t *)(0x40020000UL + 0x00UL))
// GPIOA의 BSRR 레지스터: 주소 = GPIOA 기준 주소 0x40020000 + 오프셋 0x18
#define GPIOA_BSRR  (*(volatile uint32_t *)(0x40020000UL + 0x18UL))

int main(void)
{
    RCC_AHB1ENR |= (1U << 0);           // 0번 비트(GPIOAEN)를 1로 만들어 GPIOA 클럭 켜기
    GPIOA_MODER &= ~(3U << (5 * 2));    // PA5의 모드 비트(11:10) 두 칸을 먼저 00으로 지우기
    GPIOA_MODER |=  (1U << (5 * 2));    // 01(출력 모드)로 설정

    while (1)                           // 무한 반복
    {
        GPIOA_BSRR = (1U << 5);         // 하위 16비트의 5번 비트: PA5를 High로 (LED 켜짐)
        for (volatile uint32_t i = 0; i < 500000; i++);   // 단순 딜레이 (volatile이 없으면 컴파일러가 루프를 지울 수 있음)
        GPIOA_BSRR = (1U << (5 + 16));  // 상위 16비트의 5번 비트: PA5를 Low로 (LED 꺼짐)
        for (volatile uint32_t i = 0; i < 500000; i++);   // 딜레이
    }
}
