#include "adc_monitor.h"
#include "oled_f01.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

enum { VREF_MV = 3300, ADC_MAX = 4095, SAMPLES = 16, ROW_PERIOD_MS = 100 };

// PCB-04 Rev A, frozen BOM. Every divider has a 10 kOhm lower arm.
typedef struct {
    const char *name;
    uint32_t channel;
    uint16_t upper_kohm;
} Input;

static const Input inputs[] = {
    {"SOLAR", ADC_CHANNEL_0,  56}, // J1 PA0
    {"CRANK", ADC_CHANNEL_3, 100}, // J2 PA3
    {"BAT",   ADC_CHANNEL_8,  10}, // J3 PB0
    {"BOOST", ADC_CHANNEL_1,  12}, // J4 PA1 SYS_5V
};
static bool ready;

static void send(UART_HandleTypeDef *uart, const char *s)
{
    HAL_UART_Transmit(uart, (const uint8_t *)s, (uint16_t)strlen(s), 50U);
}

void ADC_MonitorInit(ADC_HandleTypeDef *adc, UART_HandleTypeDef *uart)
{
    // F103 polling needs a single rank to distinguish each conversion.
    // Leave CubeMX's four analog GPIOs in place and select rank 1 per input.
    adc->Init.ScanConvMode = ADC_SCAN_DISABLE;
    adc->Init.NbrOfConversion = 1;
    ready = HAL_ADC_Init(adc) == HAL_OK && HAL_ADCEx_Calibration_Start(adc) == HAL_OK;
    if (!ready) {
        send(uart, "ADC1 INIT ERROR\r\n");
    }
    send(uart, "type,ms,input,mean_code,vin_mV,vref_mV,status,oled\r\n");
}

static bool sample(ADC_HandleTypeDef *adc, const Input *input, uint32_t *sum, bool *clipped)
{
    ADC_ChannelConfTypeDef config = {
        .Channel = input->channel,
        .Rank = ADC_REGULAR_RANK_1,
        .SamplingTime = ADC_SAMPLETIME_239CYCLES_5,
    };
    if (!ready || HAL_ADC_ConfigChannel(adc, &config) != HAL_OK) {
        return false;
    }
    // Discard the first conversion after the multiplexer changes.
    for (unsigned i = 0; i <= SAMPLES; ++i) {
        if (HAL_ADC_Start(adc) != HAL_OK || HAL_ADC_PollForConversion(adc, 5U) != HAL_OK) {
            HAL_ADC_Stop(adc);
            return false;
        }
        uint32_t code = HAL_ADC_GetValue(adc);
        if (i != 0) {
            *sum += code;
            *clipped |= code >= ADC_MAX;
        }
    }
    return HAL_ADC_Stop(adc) == HAL_OK;
}

void ADC_MonitorPoll(ADC_HandleTypeDef *adc, I2C_HandleTypeDef *i2c, UART_HandleTypeDef *uart)
{
    static uint32_t last;
    static unsigned row;
    const uint32_t now = HAL_GetTick();
    if (now - last < ROW_PERIOD_MS) {
        return;
    }
    last = now;
    const Input *input = &inputs[row];
    uint32_t sum = 0;
    bool clipped = false;
    bool valid = sample(adc, input, &sum, &clipped);
    char line[24], values[32], record[96];
    const char *status;
    if (!valid || clipped) {
        status = valid ? "SAT" : "ERR";
        snprintf(line, sizeof(line), "%-5s    %s", input->name, status);
        strcpy(values, "NA,NA");
    } else {
        // Round only at the output. A 32-bit product overflows at high codes.
        const uint32_t denom = SAMPLES * ADC_MAX * 10U;
        const uint64_t scaled = (uint64_t)sum * VREF_MV * (input->upper_kohm + 10U);
        const unsigned mv = (unsigned)((scaled + denom / 2U) / denom);
        const unsigned cv = (mv + 5U) / 10U;
        snprintf(line, sizeof(line), "%-5s  %2u.%02u V", input->name, cv / 100U, cv % 100U);
        snprintf(values, sizeof(values), "%u,%u", (unsigned)((sum + SAMPLES / 2U) / SAMPLES), mv);
        status = "OK";
    }
    bool displayed = OLED_MonitorRow(i2c, row, line) == HAL_OK;
    snprintf(record, sizeof(record), "ADC,%lu,%s,%s,%u,%s,%s\r\n",
             (unsigned long)now, input->name, values, (unsigned)VREF_MV, status, displayed ? "OK" : "ERR");
    send(uart, record);
    row = (row + 1U) % (sizeof(inputs) / sizeof(inputs[0]));
}
