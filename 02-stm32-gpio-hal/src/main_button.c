/*
 * 날짜: 2026-12-17
 * 목적: NUCLEO-F446RE 사용자 버튼(B1, PC13)을 누르는 동안 LED(LD2, PA5) 켜기 (HAL 버전)
 * 실험 결과: B1 버튼을 누르는 동안 LD2가 켜지고, 떼면 꺼지는 것을 확인함
 */

#include "stm32f4xx_hal.h"                // HAL 라이브러리 헤더 포함

void SysTick_Handler(void)                // 1ms마다 자동 호출되는 SysTick 인터럽트 핸들러
{
    HAL_IncTick();                        // HAL이 경과 시간(ms)을 셀 수 있게 카운터를 1 증가
}

int main(void)
{
    HAL_Init();                           // HAL 초기화 (SysTick을 1ms 주기로 설정 등)

    __HAL_RCC_GPIOA_CLK_ENABLE();         // GPIOA 포트에 클럭 공급 (LED용 PA5)
    __HAL_RCC_GPIOC_CLK_ENABLE();         // GPIOC 포트에 클럭 공급 (버튼용 PC13, 이게 없으면 읽기가 안 됨)

    GPIO_InitTypeDef gpio = {0};          // GPIO 설정 구조체를 0으로 초기화

    gpio.Pin   = GPIO_PIN_5;              // 설정할 핀: PA5 (보드의 LD2 LED)
    gpio.Mode  = GPIO_MODE_OUTPUT_PP;     // 푸시풀 출력 모드
    gpio.Pull  = GPIO_NOPULL;             // 내부 풀업/풀다운 사용 안 함
    gpio.Speed = GPIO_SPEED_FREQ_LOW;     // 출력 속도: 낮음 (LED에는 충분)
    HAL_GPIO_Init(GPIOA, &gpio);          // 위 설정을 GPIOA에 적용

    gpio.Pin  = GPIO_PIN_13;              // 설정할 핀: PC13 (보드의 파란 B1 버튼)
    gpio.Mode = GPIO_MODE_INPUT;          // 입력 모드 (핀의 전압 상태를 읽기만 함)
    gpio.Pull = GPIO_NOPULL;              // 보드에 풀업 저항이 이미 있어서 내부 풀업은 불필요
    HAL_GPIO_Init(GPIOC, &gpio);          // 위 설정을 GPIOC에 적용

    while (1)                             // 무한 반복
    {
        if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13) == GPIO_PIN_RESET)  // PC13이 LOW면 버튼이 눌린 상태
        {
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);      // 눌렸으면 LED 켜기
        }
        else                                                          // 안 눌린 상태(HIGH)면
        {
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);    // LED 끄기
        }
    }
}
