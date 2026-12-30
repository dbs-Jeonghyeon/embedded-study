# STM32 ADC 및 ADC + PWM + UART 통합 실습 (8주차)

날짜: 2026-12-30
보드: NUCLEO-F446RE / 환경: VS Code + PlatformIO (framework=stm32cube)

## 한 일
- ADC 기본 개념, 해상도, 채널, 샘플링 시간 학습
- MCU 내부 온도 센서를 이용한 HAL 방식 ADC 측정 및 UART 출력 → 정상 동작 확인
- 레지스터 직접 제어 방식 ADC 구현 → 정상 동작 확인
- 비트 시프트, OR, AND 연산의 사용 목적 학습
- ADC + PWM + UART 통합 실습 → 정상 동작 확인

## 개념 정리
- ADC(Analog-to-Digital Converter): 아날로그 전압을 디지털 정수로 변환하는 주변장치
- Resolution: 입력 전압을 구분하는 해상도. 12비트는 0~4095의 4096개 값 표현
- Channel: 측정할 ADC 입력 선택
- Sampling Time: ADC가 입력 전압을 받아들이는 시간
- Single Conversion: 시작 명령마다 한 번 변환
- Continuous Conversion: 시작 후 자동으로 연속 변환
- Polling: 상태 플래그를 반복적으로 확인하는 방식

## 주요 설정 및 레지스터

| 항목 | 설정 |
|---|---|
| ADC | ADC1 |
| 입력 | MCU 내부 온도 센서 (Channel 18) |
| 해상도 | 12비트 |
| ADC 클럭 | APB2 클럭 / 4 |
| 샘플링 시간 | 480 ADC 클럭 사이클 |
| 변환 방식 | Single Conversion, Software Start |
| 데이터 정렬 | 오른쪽 정렬 |
| UART | USART2, PA2(TX)/PA3(RX), 115200 baud |

| 레지스터 | 역할 |
|---|---|
| RCC APB2ENR | ADC1 클럭 활성화 |
| CR1, CR2 | ADC 동작 방식 및 변환 제어 |
| CCR | ADC 공통 설정 (ADCPRE, TSVREFE) |
| SMPR1 | Channel 18 샘플링 시간 설정 |
| SQR1 | 변환 시퀀스 길이 설정 |
| SQR3 | 변환 채널 및 순서 설정 |
| SR | 상태 플래그 확인 |
| DR | 변환 결과 저장 |

## 실습

### 1. HAL 방식 ADC
- 프로젝트: stm32_adc
- HAL_ADC_Init()으로 ADC 기본 설정
- HAL_ADC_ConfigChannel()으로 내부 온도 센서 설정
- HAL_ADC_Start() → HAL_ADC_PollForConversion() → HAL_ADC_GetValue() → HAL_ADC_Stop()
- ADC 값과 환산 전압을 UART로 약 1초마다 출력
- 결과: 실제 보드에서 정상 출력 확인

### 2. 레지스터 직접 제어 방식 ADC
- 프로젝트: stm32_adc_reg
- RCC로 ADC1 클럭 활성화
- CR1, CR2, CCR, SMPR1, SQR1, SQR3를 이용해 ADC 설정
- CR2의 ADON으로 ADC 활성화
- CR2의 SWSTART로 변환 시작
- SR의 EOC 플래그 확인 후 DR에서 결과 읽기
- SysTick 폴링으로 시간 지연 구현
- 결과: 실제 보드에서 ADC 값 및 전압 정상 출력 확인

핵심 코드:

```c
ADC1->CR2 |= (1U << 30);       // SWSTART: 변환 시작
while (!(ADC1->SR & (1U << 1))) {}  // EOC: 완료 대기
return ADC1->DR;               // 결과 읽기
```

### 3. ADC + PWM + UART 통합
- 프로젝트: stm32_adc_pwm_uart
- 내부 온도 센서 → ADC1 → CPU에서 듀티비 계산 → TIM2 PWM으로 LED 밝기 제어
- USART2로 ADC 값, 환산 전압, PWM 듀티비 출력
- PWM: TIM2_CH1, PA5(AF1), LD2, ARR=999, 목표 주파수 1kHz
- 최초 ADC 값을 기준값으로 저장하고 변화량을 3배 확대하여 듀티비 계산
- 듀티비를 0~100%로 제한하고 CCR1에 반영
- 약 0.5초마다 측정, 제어, 출력 반복
- 결과: 통합 실습 정상 동작 확인

```c
voltage_mv = adc_value * 3300U / 4095U;
duty = 50 + ((int32_t)adc_value - (int32_t)baseline) * 3;
```

예: 기준 ADC 값 970, 현재 ADC 값 975이면 듀티비는 65%이다. (설명용 예시)

## HAL과 레지스터 방식 비교

| 기능 | HAL | 레지스터 직접 제어 |
|---|---|---|
| ADC 초기화 | HAL_ADC_Init() | CR1, CR2, CCR |
| 채널 설정 | HAL_ADC_ConfigChannel() | SQR1, SQR3, SMPR1, CCR |
| 변환 시작 | HAL_ADC_Start() | CR2 SWSTART |
| 완료 확인 | HAL_ADC_PollForConversion() | SR EOC |
| 결과 읽기 | HAL_ADC_GetValue() | DR |

## 문제 해결
- 최초 HAL 실습에서 Serial Monitor는 연결됐으나 ADC 값이 출력되지 않음
- SysTick_Handler()에서 HAL_IncTick()을 호출하도록 보완하고 초기화 확인 및 오류 메시지를 추가
- 수정 후 정상 동작 확인. 최초 장애의 정확한 원인은 별도 검증하지 않음

## 실습 결과 및 한계
- HAL, 레지스터 직접 제어, ADC + PWM + UART 통합 실습 모두 정상 동작 확인
- 센서 입력 → 데이터 처리 → LED 제어 및 PC 통신의 기본 임베디드 시스템 구조 이해
- 전압은 기준 전압 3.3V를 가정한 근삿값이며 실제 온도(°C)를 계산한 것은 아님
- 내부 온도 센서는 주변 공기가 아닌 MCU 칩 내부 온도를 반영함
- 레지스터 방식은 폴링과 블로킹 지연을 사용하며 ADC 변환 실패 시 타임아웃 처리가 필요함
- PWM 주파수는 계산값이며 오실로스코프로 실측하지 않음

## 코드
- [HAL 방식 ADC](../08-stm32-adc-hal/src/main.c)
- [레지스터 직접 제어 방식 ADC](../09-stm32-adc-register/src/main.c)
- [ADC + PWM + UART 통합](../10-stm32-adc-pwm-uart/src/main.c)

## 다음 학습
- UART 명령 수신 및 GPIO/PWM 제어
- Python을 활용한 측정 데이터 저장 및 그래프 출력

## 참고 자료
- STM32F446xx Reference Manual (RM0390)
- STM32F446xC/E Datasheet
