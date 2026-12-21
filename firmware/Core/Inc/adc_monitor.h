#ifndef ADC_MONITOR_H
#define ADC_MONITOR_H

#include "stm32f1xx_hal.h"

void ADC_MonitorInit(ADC_HandleTypeDef *adc, UART_HandleTypeDef *uart);
void ADC_MonitorPoll(ADC_HandleTypeDef *adc, I2C_HandleTypeDef *i2c, UART_HandleTypeDef *uart);

#endif
