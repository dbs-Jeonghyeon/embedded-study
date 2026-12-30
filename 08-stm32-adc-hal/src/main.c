#include "stm32f4xx_hal.h"
#include <stdio.h>
#include <string.h>

ADC_HandleTypeDef hadc1;
UART_HandleTypeDef huart2;

void UART2_Init(void);
void ADC1_Init(void);
void UART_Print(const char *msg);
void Error_Handler(void);

// SysTick 인터럽트 처리
void SysTick_Handler(void)
{
    HAL_IncTick();
}

int main(void)
{
    HAL_Init();

    UART2_Init();
    UART_Print("UART Ready\r\n");

    ADC1_Init();
    UART_Print("ADC Ready\r\n");

    uint32_t adc_value;
    uint32_t voltage_mv;
    char msg[100];

    while (1)
    {
        if (HAL_ADC_Start(&hadc1) != HAL_OK)
            Error_Handler();

        if (HAL_ADC_PollForConversion(&hadc1, 100) != HAL_OK)
            Error_Handler();

        adc_value = HAL_ADC_GetValue(&hadc1);

        HAL_ADC_Stop(&hadc1);

        voltage_mv = adc_value * 3300U / 4095U;

        snprintf(
            msg, sizeof(msg),
            "ADC: %lu | Voltage: %lu mV\r\n",
            (unsigned long)adc_value,
            (unsigned long)voltage_mv
        );

        UART_Print(msg);

        HAL_Delay(1000);
    }
}

// ADC 초기화
void ADC1_Init(void)
{
    __HAL_RCC_ADC1_CLK_ENABLE();

    hadc1.Instance = ADC1;
    hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
    hadc1.Init.Resolution = ADC_RESOLUTION_12B;
    hadc1.Init.ScanConvMode = DISABLE;
    hadc1.Init.ContinuousConvMode = DISABLE;
    hadc1.Init.DiscontinuousConvMode = DISABLE;
    hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
    hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    hadc1.Init.NbrOfConversion = 1;
    hadc1.Init.DMAContinuousRequests = DISABLE;
    hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;

    if (HAL_ADC_Init(&hadc1) != HAL_OK)
        Error_Handler();

    ADC_ChannelConfTypeDef sConfig = {0};

    sConfig.Channel = ADC_CHANNEL_TEMPSENSOR;
    sConfig.Rank = 1;
    sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;

    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
        Error_Handler();

    HAL_Delay(1);
}

// UART 초기화
void UART2_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART2;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;

    if (HAL_UART_Init(&huart2) != HAL_OK)
    {
        while (1) {}
    }
}

// UART 문자열 출력
void UART_Print(const char *msg)
{
    HAL_UART_Transmit(
        &huart2,
        (uint8_t *)msg,
        strlen(msg),
        100
    );
}

// 오류 처리
void Error_Handler(void)
{
    UART_Print("ERROR\r\n");

    while (1)
    {
    }
}
