# STM32 UART 수신 및 UART + PWM 통합 실습 (8주차)

날짜: 2026-12-31
보드: NUCLEO-F446RE / 환경: VS Code + PlatformIO (framework=stm32cube)

## 한 일
- UART 송신과 수신 원리 학습
- HAL 방식 UART 수신 및 LED ON/OFF 제어 → 정상 동작 확인
- 레지스터 직접 제어 방식 UART 수신 → 정상 동작 확인
- RXNE, TXE, SR, DR 및 블로킹과 폴링 수신 학습
- UART + PWM 통합 실습 및 명령별 듀티비 제어 코드 학습

## 핵심 개념
- TX(Transmit): 데이터 송신
- RX(Receive): 데이터 수신
- Blocking: 수신할 데이터가 올 때까지 메인 실행 흐름이 대기하는 방식
- Polling: 상태 플래그를 반복적으로 확인하는 방식
- 문자 '1'과 정수 1은 다르다. 키보드로 입력한 '1'은 ASCII 값 49이다.
- RXNE: 수신 데이터가 준비되면 1이 되고, CPU가 DR을 읽으면 자동으로 0이 된다.

## 주요 설정

| 항목 | 설정 |
|---|---|
| UART | USART2 |
| TX / RX | PA2 / PA3 (AF7) |
| 통신 설정 | 115200 baud, 8N1 |
| LED | LD2, PA5 |
| PWM | TIM2_CH1, PA5 (AF1) |
| PSC / ARR | 15 / 999 |
| PWM 주파수 | 1 kHz (TIM2 클럭 16 MHz 기준) |

## 실습

### 1. HAL 방식 UART 수신
- 프로젝트: Day14_UART_RX
- HAL_UART_Receive()로 문자 1개를 수신하고 rx_data에 저장
- '1' 입력 시 LED ON, '0' 입력 시 LED OFF
- HAL_MAX_DELAY 사용으로 입력이 올 때까지 대기
- 입력이 없으면 명령 판단을 하지 않고 LED 상태를 유지
- 결과: 실제 보드 동작 확인

```c
if (HAL_UART_Receive(&huart2, &rx_data, 1, HAL_MAX_DELAY) == HAL_OK)
{
    // 수신 성공 후 명령 판단
}
```

### 2. 레지스터 직접 제어 방식 UART 수신
- 프로젝트: Day14_UART_RX_REG
- SR의 RXNE 비트로 수신 여부 확인
- DR을 읽어 수신 데이터를 가져옴
- 수신 데이터가 없으면 if문을 건너뛰고 반복
- TXE 확인 후 DR에 데이터를 기록하여 송신
- 결과: 실제 보드 동작 확인

```c
if (USART2->SR & USART_SR_RXNE)
{
    uint8_t rx_data = USART2->DR;
}
```

| 레지스터 / 비트 | 역할 |
|---|---|
| SR (Status Register) | 상태 확인 |
| DR (Data Register) | 데이터 읽기 및 쓰기 |
| RXNE (Read Data Register Not Empty) | 수신 데이터가 있는지 확인 |
| TXE (Transmit Data Register Empty) | 새 송신 데이터를 기록할 수 있는지 확인 |
| BRR (Baud Rate Register) | 통신 속도 설정 |
| CR1 | USART 활성화 및 송수신 설정 |

### 3. UART + PWM 통합 실습
- 프로젝트: Day14_UART_PWM
- UART로 명령을 수신하고 switch문으로 입력값 구분
- TIM2의 CCR1을 변경하여 PWM 듀티비 조절
- 명령 처리 결과를 UART로 PC에 출력
- PSC와 ARR은 고정하고 CCR1만 변경

| 입력 | CCR1 | 듀티비 |
|---|---:|---:|
| 0 | 0 | 0% |
| 1 | 250 | 25% |
| 2 | 500 | 50% |
| 3 | 750 | 75% |
| 4 | 1000 | 100% |

```c
case '2':
    TIM2->CCR1 = 500;
    UART_Send("Duty: 50%\r\n");
    break;
```

동작 흐름: PC 명령 입력 → UART 수신 → 명령 판단 → CCR1 변경 → LED 밝기 조절 → 결과 송신

## HAL과 레지스터 방식 비교

| 기능 | HAL | 레지스터 직접 제어 |
|---|---|---|
| 데이터 수신 | HAL_UART_Receive() | RXNE 확인 후 DR 읽기 |
| 데이터 송신 | HAL_UART_Transmit() | TXE 확인 후 DR 쓰기 |
| LED 제어 | HAL_GPIO_WritePin() | GPIOA BSRR |
| 입력 대기 | 블로킹 수신 | 반복문에서 폴링 수신 |

## 문제 해결
- 최초 업로드 시 빌드 오류 발생. 오류 원인은 확인하지 못함.
- Serial Monitor 연결 후 LED가 반응하지 않는 문제 발생
- SysTick_Handler()에서 HAL_IncTick()을 호출하도록 추가하고, 시작 시 LED 3회 점멸 및 UART 응답을 추가한 뒤 정상 동작 확인
- 정확한 장애 원인은 별도로 분리 검증하지 않음

## 실습 결과 및 한계
- HAL 및 레지스터 방식으로 PC에서 STM32의 LED를 제어하는 실습 완료
- UART + PWM 통합 코드의 명령 수신 및 밝기 제어 원리 이해
- 통합 실습의 실물 동작 여부는 대화에서 별도로 확인되지 않음
- 레지스터 방식은 기본 16 MHz 클럭을 전제로 하며, PWM 주파수는 계산값임
- 수신은 폴링 방식이며 송신은 TXE를 기다리는 블로킹 방식임
- 정확한 학습 소요 시간은 확인하지 못함

## 코드
- [HAL 방식 UART RX](../11-stm32-uart-rx-hal/src/main.c)
- [레지스터 직접 제어 UART RX](../12-stm32-uart-rx-register/src/main.c)
- [UART + PWM 통합](../13-stm32-uart-pwm/src/main.c)

## 다음 학습
- Python을 활용한 STM32 데이터 수신 및 저장, 그래프 출력

## 참고 자료
- STM32F446xx Reference Manual (RM0390)
- STM32F446xC/E Datasheet
