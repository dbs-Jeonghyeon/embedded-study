# STM32 보드 첫 업로드 (6주차)

날짜: 2026-12-17
보드: NUCLEO-F446RE / 환경: VS Code + PlatformIO (framework=stm32cube)

## 한 일
- ST-LINK 드라이버 문제 해결 (Zadig, WinUSB)
- HAL 버전 LED 깜빡이기 업로드 (f446_pio_gpio) → LD2 깜빡임 확인
- 레지스터 직접 제어 버전 LED 깜빡이기 업로드 (f446_pio_reg) → LD2 깜빡임 확인
- 사용자 버튼(B1, PC13)을 누르는 동안 LED(LD2, PA5) 켜기 (HAL) → 동작 확인

## 개념 정리
- 업로드 구조: PlatformIO가 빌드한 firmware.elf를 OpenOCD가 ST-LINK를 통해 MCU에 쓴다
- 사용자 버튼 B1(PC13): 누르면 LOW, 안 누르면 HIGH (보드에 풀업 저항이 있어 코드에서 풀업 설정 불필요)
- PC13은 GPIOC 포트라서 GPIOA 클럭과 별개로 GPIOC 클럭을 켜야 읽을 수 있다
- 빌드 결과 크기(Flash used)로 어떤 펌웨어가 올라갔는지 구분 가능 (HAL blink 1204 bytes, 레지스터 blink 340 bytes)

## 실습

### 1. 업로드 실패 (LIBUSB_ERROR_NOT_FOUND)
- 문제 발생: 빌드는 SUCCESS인데 업로드에서 `LIBUSB_ERROR_NOT_FOUND`, `OpenOCD init failed`
- 원인: 윈도우에 ST-LINK 디버그 인터페이스용 WinUSB 드라이버가 없어서 OpenOCD가 장치를 열지 못함 (장치 관리자에는 COM 포트만 보였음)
- 해결: Zadig에서 `ST-Link Debug (Interface 0)`에만 WinUSB 드라이버를 설치 (mass storage, VCP Ctrl은 건드리지 않음)
- 배운 점: 빌드 성공과 업로드 성공은 별개이고, 업로드 오류는 코드가 아니라 드라이버·연결 문제일 수 있다

### 2. 버튼 코드를 올렸는데 계속 깜빡임
- 문제 발생: 버튼 코드를 업로드했는데 LED가 계속 깜빡임
- 원인: VS Code에 열려 있던 프로젝트가 f446_pio_reg였고, 코드는 f446_pio_gpio에 붙여 넣어서 이전 펌웨어가 계속 올라감
- 해결: 업로드 로그 맨 위의 "폴더 ○○에서 작업 실행 중"으로 원인 확인 후, 맞는 프로젝트(f446_pio_gpio)를 열어 다시 업로드
- 배운 점: 업로드 전에 로그의 폴더명과 Flash used 크기를 확인한다

## 코드
- f446_pio_gpio/src/main.c (HAL 깜빡이, 버튼 입력)
- f446_pio_reg/src/main.c (레지스터 깜빡이)
