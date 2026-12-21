#ifndef OLED_F01_H
#define OLED_F01_H

#include "stm32f1xx_hal.h"

void OLED_F01_Run(I2C_HandleTypeDef *i2c, UART_HandleTypeDef *uart);
#ifdef CAPSTONE_ADC_MONITOR
HAL_StatusTypeDef OLED_MonitorRow(I2C_HandleTypeDef *i2c, uint8_t row, const char *text);
#endif

#endif
