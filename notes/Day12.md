# STM32 Timer 및 PWM (7주차)

날짜: 2026-12-24
보드: NUCLEO-F446RE / 환경: VS Code + PlatformIO (framework=stm32cube)

## 한 일
- Timer, PWM, Duty Cycle의 개념 및 계산 방법 학습
- HAL 방식 TIM2 PWM을 이용한 LD2 밝기 제어 구현 → 동작 확인
- 레지스터 직접 제어 방식 PWM 구현 → 동작 확인
- Timer 주요 레지스터의 역할 학습
- 비트 시프트 및 OR 연산 복습

## 개념 정리
- Timer: 입력 클럭을 기반으로 카운트하며 시간 측정, 주기적 이벤트 및 PWM 생성 등에 사용되는 하드웨어 주변장치
- PWM(Pulse Width Modulation): 디지털 출력의 펄스 폭을 조절하는 방식
- Duty Cycle: 한 주기 동안 HIGH 상태가 유지되는 시간의 비율
- PSC(Prescaler): Timer 카운트 속도 조절
- ARR(Auto-Reload Register): 업카운팅 시 최대 카운트 값 설정
- CNT(Counter): 현재 카운트 값
- CCR(Capture/Compare Register): PWM 출력 비교 기준값 설정
- CCMR(Capture/Compare Mode Register): 캡처 및 비교 모드 설정
- CCER(Capture/Compare Enable Register): 채널 출력 활성화 및 극성 설정
- CR(Control Register): Timer 동작 제어
- EGR(Event Generation Register): 소프트웨어 이벤트 발생
- SR(Status Register): 상태 플래그 확인
- CEN(Counter Enable): Timer 카운터 활성화
- Preload: 변경된 ARR 또는 CCR 값을 미리 저장하고 업데이트 이벤트에서 적용하는 기능

## PWM 계산
- 카운트 주파수 = Timer 입력 클럭 / (PSC + 1)
- PWM 주파수 = Timer 입력 클럭 / [(PSC + 1) × (ARR + 1)]
- Duty Cycle(%) = CCR / (ARR + 1) × 100
  (업카운팅 PWM Mode 1, 활성 HIGH 기준)

| 설정 항목 | 값 |
|---|---|
| Timer | TIM2 |
| Channel | CH1 |
| 출력 핀 | PA5 (AF1), LD2 |
| Timer 입력 클럭 | 16MHz 가정 |
| PSC | 15 |
| ARR | 999 |
| CNT 주파수 | 1MHz |
| PWM 주파수 | 1kHz |
| CCR1 | 0~1000 |
| Duty Cycle | 0~100% |

## 실습

### 1. HAL 방식 PWM 제어
- 프로젝트: f446_pio_pwm
- GPIOA 및 TIM2 클럭 활성화
- PA5를 GPIO_MODE_AF_PP, GPIO_AF1_TIM2로 설정
- TIM_HandleTypeDef 구조체를 이용하여 Timer 설정
- Prescaler = 15, Period = 999, CounterMode = UP
- HAL_TIM_PWM_Init()으로 Timer 초기화
- TIM_OC_InitTypeDef를 이용하여 PWM Mode 1 설정
- Pulse = 0으로 초기 CCR 값 설정
- HAL_TIM_PWM_ConfigChannel()으로 PWM 채널 설정
- HAL_TIM_PWM_Start()로 PWM 출력 시작
- __HAL_TIM_SET_COMPARE()를 이용하여 CCR 값 변경
- HAL_Delay(10)으로 밝기 변경 간격 설정
- 결과: LD2가 점점 밝아졌다가 어두워지는 동작 반복 확인
- 배운 점: Timer를 이용하여 PWM 신호를 자동으로 생성하고 CCR 값을 변경하여 LED 밝기를 조절할 수 있다.

### 2. 레지스터 직접 제어 방식 PWM
- 프로젝트: f446_pio_pwm_reg
- CMSIS 헤더와 SysTick 인터럽트를 이용하여 delay_ms() 구현
- RCC AHB1ENR, APB1ENR: GPIOA 및 TIM2 클럭 활성화
- GPIO MODER: PA5를 Alternate Function 모드로 설정
- GPIO OTYPER: Push-Pull 설정
- GPIO OSPEEDR: Low Speed 설정
- GPIO PUPDR: Pull-up/Pull-down 비활성화
- GPIO AFR[0]: PA5의 대체 기능을 AF1(TIM2)로 설정
- TIM2 PSC = 15, ARR = 999, CCR1 = 0, CNT = 0 설정
- CCMR1: PWM Mode 1 및 CCR Preload 활성화
- CCER: Channel 1 출력 활성화
- CR1의 ARPE 비트: ARR Preload 활성화
- EGR의 UG 비트: 업데이트 이벤트 발생 및 설정값 적용
- SR: 상태 플래그 초기화
- CR1의 CEN 비트: Timer 시작
- TIM2->CCR1 값을 직접 변경하여 LED 밝기 조절
- 결과: HAL 방식과 동일한 LED 밝기 변화 정상 동작 확인
- 배운 점: HAL 함수의 PWM 설정 및 출력 제어 기능을 레지스터 직접 제어 방식으로 구현할 수 있다.

## 비트 연산 복습
- U: Unsigned 정수 상수
- <<: 비트를 왼쪽으로 이동
- |: 비트 OR 연산으로 설정값 조합
- &: 비트 AND 연산
- ~: 비트 NOT 연산
- =: 레지스터 전체 값 대입
- |=: 기존 비트를 유지하면서 지정한 비트를 1로 설정
- &= ~mask: 지정한 비트를 0으로 설정

예시: `TIM2->CCMR1 = (6U << 4) | (1U << 3);`

- 6U << 4 = 0110 0000 (PWM Mode 1 설정)
- 1U << 3 = 0000 1000 (CCR Preload 활성화)
- OR 연산 결과 = 0110 1000 (0x68, 104)
- 비트 시프트와 OR 연산을 이용하면 하나의 레지스터에 여러 설정값을 동시에 기록할 수 있다.

## 핵심 비교

| 기능 | HAL | 레지스터 직접 제어 |
|---|---|---|
| 클럭 활성화 | HAL RCC 매크로 | RCC AHB1ENR, APB1ENR |
| GPIO 설정 | HAL_GPIO_Init() | GPIO MODER 등 |
| 대체 기능 | GPIO_AF1_TIM2 | GPIO AFR[0] |
| PSC 설정 | Init.Prescaler | TIM2 PSC |
| ARR 설정 | Init.Period | TIM2 ARR |
| CCR 초기 설정 | Pulse | TIM2 CCR1 |
| PWM 초기화 및 채널 설정 | HAL_TIM_PWM_Init(), HAL_TIM_PWM_ConfigChannel() | CCMR1, CCER 등 |
| PWM 시작 | HAL_TIM_PWM_Start() | CCER, CR1 CEN |
| Duty Cycle 변경 | __HAL_TIM_SET_COMPARE() | TIM2 CCR1 직접 기록 |
| 시간 측정 | HAL_IncTick() | SysTick 및 ms_ticks |
| 시간 지연 | HAL_Delay() | delay_ms() |

## 문제 해결
- 초기 HAL 실습 중 LD2가 켜지지 않는 현상 발생
- SysTick_Handler()에서 HAL_IncTick()을 호출하도록 코드 보완
- GPIO 출력 단독 테스트를 통한 문제 해결 시도
- 최종적으로 PWM 정상 동작 확인
- 최초 장애의 정확한 원인은 확인되지 않음

## 실습 결과 및 한계
- HAL 방식과 레지스터 직접 제어 방식 모두 실제 보드에서 정상 동작 확인
- PSC와 ARR을 통해 PWM 주파수를 결정하고 CCR을 통해 Duty Cycle을 조절할 수 있다.
- 하드웨어 Timer가 PWM 신호를 자동으로 생성하며 CPU는 CCR 값을 변경한다.
- PWM 주파수 1kHz는 Timer 입력 클럭 16MHz를 기준으로 계산한 값이며 실제 주파수 측정은 수행하지 않았다.
- 현재 밝기 변경 간격은 블로킹 방식으로 구현되어 있으므로 추후 비블로킹 방식으로 개선할 수 있다.

## 코드
- [HAL 방식 PWM](../06-stm32-pwm-hal/src/main.c)
- [레지스터 직접 제어 방식 PWM](../07-stm32-pwm-register/src/main.c)

## 다음 학습
- ADC 기본 개념 및 아날로그 입력값 측정
- UART 명령 수신 및 PWM 또는 GPIO 연동

## 참고 자료
- STM32F446xx Reference Manual (RM0390)
- STM32F446xC/E Datasheet
