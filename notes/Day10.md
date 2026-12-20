# STM32 버튼 인터럽트 및 디바운싱 (6주차)

날짜: 2026-12-20
보드: NUCLEO-F446RE / 환경: VS Code + PlatformIO (framework=stm32cube)

## 한 일
- HAL 방식 버튼 인터럽트 구현 (f446_pio_exti) → 동작 확인
- HAL_GetTick()을 이용한 50ms 디바운싱 적용 → 동작 확인
- 레지스터 직접 제어 방식 버튼 인터럽트 구현 (f446_pio_exti_reg) → 동작 확인
- SysTick 타이머 직접 설정 및 50ms 디바운싱 적용 → 동작 확인
- 잘못된 프로젝트의 펌웨어가 업로드되는 문제 해결

## 개념 정리
- 폴링(Polling): CPU가 반복적으로 입력 상태를 확인하는 방식
- 인터럽트(Interrupt): 이벤트 발생 시 CPU가 기존 작업을 잠시 중단하고 인터럽트 처리 함수(ISR)를 실행하는 방식
- SYSCFG: GPIO 핀과 EXTI 라인을 연결하는 시스템 설정 장치
- EXTI: 외부 입력 신호의 변화를 감지하여 인터럽트 요청을 생성하는 장치
- NVIC: 인터럽트의 활성화 및 우선순위를 관리하는 장치
- ISR: 인터럽트 발생 시 CPU가 실행하는 처리 함수
- 상승 에지(Rising Edge): LOW → HIGH
- 하강 에지(Falling Edge): HIGH → LOW
- 디바운싱(Debouncing): 물리적 버튼의 접점 바운싱으로 인한 중복 입력 처리를 방지하는 기법
- SysTick: Cortex-M4 코어에 내장된 타이머로, 주기적인 인터럽트를 통해 시간을 측정할 수 있다
- volatile: 인터럽트 등에서 변경되는 변수를 접근할 때 컴파일러가 해당 접근을 임의로 생략하지 않도록 하는 키워드

## 실습

### 1. HAL 방식 버튼 인터럽트
- 프로젝트: f446_pio_exti
- PC13을 GPIO_MODE_IT_FALLING으로 설정
- HAL_NVIC_SetPriority()로 인터럽트 우선순위 설정
- HAL_NVIC_EnableIRQ()로 EXTI15_10 인터럽트 활성화
- EXTI15_10_IRQHandler()에서 HAL 인터럽트 처리 함수 호출
- HAL_GPIO_EXTI_Callback()에서 LED 상태 반전
- 결과: 버튼을 누를 때마다 LED 상태가 반전되고, 버튼을 떼어도 상태가 유지됨

### 2. HAL 방식 디바운싱
- HAL_GetTick()으로 현재 시간(ms) 확인
- 마지막으로 처리한 버튼 입력과 현재 입력의 시간 차이 계산
- 50ms 이상 경과한 입력만 LED 상태 반전 처리
- 결과: 디바운싱 적용 후 정상 동작 확인
- 배운 점: ISR 내부에서 HAL_Delay()로 대기하지 않고 경과 시간을 비교하여 빠르게 처리해야 한다

### 3. 레지스터 직접 제어 방식 버튼 인터럽트
- 프로젝트: f446_pio_exti_reg
- RCC AHB1ENR: GPIOA, GPIOC 클럭 활성화
- RCC APB2ENR: SYSCFG 클럭 활성화
- GPIO MODER: PA5 출력, PC13 입력 설정
- SYSCFG EXTICR4: PC13과 EXTI13 연결
- EXTI RTSR: 상승 에지 비활성화
- EXTI FTSR: 하강 에지 활성화
- EXTI IMR: EXTI13 인터럽트 요청 허용
- EXTI PR: 인터럽트 발생 여부 확인 및 플래그 제거
- NVIC: CMSIS 함수를 이용하여 인터럽트 활성화 및 우선순위 설정
- GPIO ODR: XOR 연산으로 LED 출력 상태 반전
- 결과: HAL 방식과 동일한 버튼 인터럽트 동작 확인
- 배운 점: HAL 함수가 내부적으로 수행하는 레지스터 설정을 직접 구현할 수 있다

### 4. 레지스터 직접 제어 방식 디바운싱
- SystemCoreClockUpdate()로 현재 코어 클럭 정보 갱신
- SysTick LOAD: 1ms 주기에 해당하는 재장전 값 설정
- SysTick VAL: 현재 카운터 초기화
- SysTick CTRL: 코어 클럭 선택 및 타이머·인터럽트 활성화
- SysTick_Handler()에서 1ms마다 tick_ms 변수 증가
- tick_ms와 마지막으로 처리한 버튼 입력 시간을 비교하여 50ms 이상 경과한 입력만 처리
- 결과: HAL 함수 없이 디바운싱 구현 및 정상 동작 확인
- 배운 점: HAL_GetTick()과 유사한 시간 측정 기능을 SysTick을 이용해 직접 구현할 수 있다
- 한계: 50ms 이내의 정상적인 연속 입력도 무시된다

## 문제 해결

### 1. 버튼을 떼면 LED 상태가 유지되지 않음
- 문제 발생: 레지스터 인터럽트 코드를 업로드했는데 버튼을 누르는 동안만 LED가 켜짐
- 원인: 업로드 대상이 f446_pio_exti_reg가 아닌 기존 폴링 방식 프로젝트(f446_pio_gpio)로 설정되어 있었음
- 해결: 터미널의 작업 실행 폴더명을 확인하고 PlatformIO Home에서 f446_pio_exti_reg 프로젝트를 열어 다시 업로드
- 결과: 버튼을 떼어도 LED 상태가 정상적으로 유지됨
- 배운 점: 여러 PlatformIO 프로젝트를 사용할 때는 빌드 및 업로드 대상 프로젝트를 반드시 확인해야 한다

## 핵심 비교

| 기능 | HAL | 레지스터 직접 제어 |
|---|---|---|
| GPIO 설정 | HAL_GPIO_Init() | GPIO MODER 등 |
| EXTI 설정 | GPIO_MODE_IT_FALLING | SYSCFG EXTICR, EXTI FTSR, IMR |
| 플래그 제거 | HAL_GPIO_EXTI_IRQHandler() 내부 처리 | EXTI PR에 1 기록 |
| LED 반전 | HAL_GPIO_TogglePin() | GPIO ODR XOR 연산 |
| 시간 측정 | HAL_GetTick() | SysTick 및 tick_ms |
| 시간 증가 | HAL_IncTick() | tick_ms++ |

## 코드
- f446_pio_exti/src/main.c (HAL 인터럽트 및 디바운싱)
- f446_pio_exti/src/main_exti.c.txt (HAL 기본 인터럽트)
- f446_pio_exti_reg/src/main.c (레지스터 인터럽트 및 디바운싱)
- f446_pio_exti_reg/src/main_exti_reg.c.txt (레지스터 기본 인터럽트)
