# STM32 UART 통신 (7주차)

날짜: 2026-12-21, 2026-12-23
보드: NUCLEO-F446RE / 환경: VS Code + PlatformIO (framework=stm32cube)

## 한 일
- UART 기본 개념 및 통신 구조 학습
- HAL 방식 USART2 문자열 송신 구현 → 동작 확인
- 버튼 인터럽트 및 디바운싱과 UART 연동 → 동작 확인
- 레지스터 직접 제어 방식 UART 송신 구현 → 동작 확인

## 개념 정리
- UART(Universal Asynchronous Receiver/Transmitter): 공유 클럭 신호 없이 데이터를 순차적으로 송수신하는 장치
- USART: 동기 및 비동기 통신을 모두 지원하는 송수신 장치
- TX(Transmit): 데이터 송신
- RX(Receive): 데이터 수신
- Baud Rate: 초당 전송되는 심볼 수. 일반적인 UART에서는 초당 전송 비트 수와 동일
- Start Bit: 데이터 전송 시작을 나타내는 비트
- Stop Bit: 데이터 프레임 종료를 나타내는 비트
- Parity Bit: 데이터 전송 오류 검출을 위한 비트
- 8N1: 데이터 비트 8개, 패리티 없음, 정지 비트 1개
- Alternate Function(AF): GPIO 핀을 MCU 내부 주변장치의 신호 입출력에 사용하는 기능
- VCP(Virtual COM Port): USB를 통해 PC에서 사용할 수 있는 가상 시리얼 포트
- Blocking: 작업 완료 또는 오류·타임아웃이 발생할 때까지 함수가 반환되지 않는 방식
- AFR(Alternate Function Register): 대체 기능 레지스터
- BRR(Baud Rate Register): 통신 속도 설정 레지스터
- CR(Control Register): 제어 레지스터
- SR(Status Register): 상태 레지스터
- DR(Data Register): 데이터 레지스터
- TXE(Transmit Data Register Empty): 새로운 송신 데이터를 기록할 수 있는 상태
- TC(Transmission Complete): 마지막 정지 비트까지 송신 완료된 상태

## 실습

### 1. HAL 방식 UART 송신
- 프로젝트: f446_pio_uart
- GPIOA 및 USART2 클럭 활성화
- PA2(TX), PA3(RX)를 AF7로 설정
- UART_HandleTypeDef 구조체를 이용하여 통신 환경 설정
- 통신 설정: 115200 baud, 8N1, 16배 오버샘플링
- HAL_UART_Init()으로 실제 하드웨어에 설정 적용
- HAL_UART_Transmit()으로 문자열 송신
- 결과: COM8 시리얼 모니터에 Hello STM32!가 약 1초마다 출력됨
- 배운 점: UART를 이용하여 MCU 내부의 데이터를 PC에서 확인할 수 있다

### 2. 버튼 인터럽트 및 UART 연동
- PC13 버튼의 하강 에지 인터럽트 및 50ms 디바운싱 적용
- ISR에서 LED 상태 반전 및 press_count 증가
- main()에서 processed_count와 press_count를 비교
- 미처리 버튼 입력이 존재하면 UART 메시지 송신
- 결과: 버튼을 누를 때마다 LD2 상태 반전 및 Button pressed! 출력
- 배운 점: 블로킹 방식의 UART 송신을 ISR 외부에서 수행하여 인터럽트 처리 시간을 줄일 수 있다

### 3. 레지스터 직접 제어 방식 UART 송신
- 프로젝트: f446_pio_uart_reg
- RCC AHB1ENR, APB1ENR: GPIOA 및 USART2 클럭 활성화
- GPIO MODER: PA2, PA3 대체 기능 모드 설정
- GPIO OTYPER: Push-Pull 설정
- GPIO OSPEEDR: 출력 속도 설정
- GPIO PUPDR: Pull-up/Pull-down 비활성화
- GPIO AFRL: PA2 및 PA3의 대체 기능을 AF7로 설정
- USART CR1, CR2, CR3: 8N1 및 통신 환경 설정
- USART BRR: APB1 클럭 16MHz 기준 139(0x008B) 설정
- USART CR1의 TE, RE, UE 비트 활성화
- USART SR의 TXE 플래그 확인 후 DR에 데이터 기록
- TC 플래그를 통해 마지막 데이터의 송신 완료 확인
- SysTick 및 tick_ms를 이용한 1초 대기 구현
- 결과: Hello Register UART! 반복 출력 정상 동작 확인
- 배운 점: HAL_UART_Init()과 HAL_UART_Transmit()의 동작을 레지스터 직접 제어로 구현할 수 있다
- 한계: APB1 클럭 16MHz를 전제로 하며 송신 타임아웃은 미구현

## 핵심 비교

| 기능 | HAL | 레지스터 직접 제어 |
|---|---|---|
| 클럭 활성화 | HAL RCC 매크로 | RCC AHB1ENR, APB1ENR |
| GPIO 설정 | HAL_GPIO_Init() | GPIO MODER 등 |
| 대체 기능 | GPIO_AF7_USART2 | GPIO AFRL |
| 통신 속도 | Init.BaudRate | USART BRR |
| 통신 초기화 | HAL_UART_Init() | USART CR1, CR2, CR3, BRR |
| 데이터 송신 | HAL_UART_Transmit() | USART SR, DR |
| 시간 측정 | HAL_IncTick() | SysTick 및 tick_ms |
| 대기 | HAL_Delay() | delay_ms() |

## 데이터 전달 구조
- 펌웨어 업로드: PC → USB → ST-LINK → SWD → MCU Flash
- UART 출력: MCU USART2 → PA2(TX) → ST-LINK → USB(VCP) → PC
- 펌웨어는 Flash 메모리에 저장되므로 수정하지 않는 한 다시 업로드할 필요가 없다.
- UART 출력은 MCU가 프로그램을 실행하면서 송신한 데이터를 PC에 전달하는 과정이다.

## 코드
- f446_pio_uart/src/main_uart_tx.c.txt (HAL UART 기본 송신)
- f446_pio_uart/src/main.c (HAL 버튼 인터럽트 및 UART 연동)
- f446_pio_uart_reg/src/main.c (레지스터 방식 UART 송신)
