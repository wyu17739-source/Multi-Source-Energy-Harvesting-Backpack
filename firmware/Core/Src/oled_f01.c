#include "oled_f01.h"

#include <string.h>

#define DISPLAY_COLUMNS 128U
#define DISPLAY_PAGES 8U
#define OLED_COMMANDS 0x00U
#define OLED_DATA 0x40U
#define I2C_TIMEOUT_MS 60U

#ifdef CAPSTONE_ADC_MONITOR
static uint16_t monitor_address;

// Vertical columns, low bit first. Only the characters used by the dashboard.
static const uint8_t glyphs['V' - ' ' + 1][5] = {
    ['.' - ' '] = {0,0x60,0x60,0,0},
    ['0' - ' '] = {0x3e,0x51,0x49,0x45,0x3e},
    ['1' - ' '] = {0,0x42,0x7f,0x40,0},
    ['2' - ' '] = {0x62,0x51,0x49,0x49,0x46},
    ['3' - ' '] = {0x22,0x41,0x49,0x49,0x36},
    ['4' - ' '] = {0x18,0x14,0x12,0x7f,0x10},
    ['5' - ' '] = {0x27,0x45,0x45,0x45,0x39},
    ['6' - ' '] = {0x3c,0x4a,0x49,0x49,0x30},
    ['7' - ' '] = {0x01,0x71,0x09,0x05,0x03},
    ['8' - ' '] = {0x36,0x49,0x49,0x49,0x36},
    ['9' - ' '] = {0x06,0x49,0x49,0x29,0x1e},
    ['A' - ' '] = {0x7e,0x11,0x11,0x11,0x7e},
    ['B' - ' '] = {0x7f,0x49,0x49,0x49,0x36},
    ['C' - ' '] = {0x3e,0x41,0x41,0x41,0x22},
    ['E' - ' '] = {0x7f,0x49,0x49,0x49,0x41},
    ['K' - ' '] = {0x7f,0x08,0x14,0x22,0x41},
    ['L' - ' '] = {0x7f,0x40,0x40,0x40,0x40},
    ['N' - ' '] = {0x7f,0x04,0x08,0x10,0x7f},
    ['O' - ' '] = {0x3e,0x41,0x41,0x41,0x3e},
    ['R' - ' '] = {0x7f,0x09,0x19,0x29,0x46},
    ['S' - ' '] = {0x46,0x49,0x49,0x49,0x31},
    ['T' - ' '] = {0x01,0x01,0x7f,0x01,0x01},
    ['V' - ' '] = {0x1f,0x20,0x40,0x20,0x1f},
};

HAL_StatusTypeDef OLED_MonitorRow(I2C_HandleTypeDef *i2c, uint8_t row, const char *text)
{
    if (row >= 4 || !monitor_address) {
        return HAL_ERROR;
    }
    uint8_t window[] = {OLED_COMMANDS, 0x21, 0, 127, 0x22, 2*row, 2*row+1};
    uint8_t pixels[1 + DISPLAY_COLUMNS * 2] = {OLED_DATA};
    // 6 columns per label character, 12 per digit. Each row fills two pages.
    unsigned x = 1;
    for (unsigned i = 0; text[i]; ++i) {
        unsigned index = (unsigned char)text[i] - ' ';
        unsigned width = i >= 7 ? 2 : 1;
        if (index >= sizeof(glyphs) / sizeof(glyphs[0]) || x + 5 * width > DISPLAY_COLUMNS) {
            return HAL_ERROR;
        }
        for (unsigned col = 0; col < 5; ++col) {
            uint16_t bits = 0;
            for (unsigned bit = 0; bit < 7; ++bit) {
                if (glyphs[index][col] & (1U << bit)) {
                    bits |= 3U << (2 * bit);
                }
            }
            for (unsigned j = 0; j < width; ++j, ++x) {
                pixels[1 + x] = (uint8_t)bits;
                pixels[1 + DISPLAY_COLUMNS + x] = (uint8_t)(bits >> 8);
            }
        }
        x += width;
    }
    if (HAL_I2C_Master_Transmit(i2c, monitor_address, window, sizeof(window), I2C_TIMEOUT_MS) != HAL_OK) {
        return HAL_ERROR;
    }
    return HAL_I2C_Master_Transmit(i2c, monitor_address, pixels, sizeof(pixels), I2C_TIMEOUT_MS);
}
#endif

// Fixed F01 text, drawn as 5x7 glyphs with a blank column between letters.
static const uint8_t title_pixels[] = {
    0x3e, 0x41, 0x41, 0x41, 0x22, 0x00,  // C
    0x7e, 0x11, 0x11, 0x11, 0x7e, 0x00,  // A
    0x7f, 0x09, 0x09, 0x09, 0x06, 0x00,  // P
    0x46, 0x49, 0x49, 0x49, 0x31, 0x00,  // S
    0x01, 0x01, 0x7f, 0x01, 0x01, 0x00,  // T
    0x3e, 0x41, 0x41, 0x41, 0x3e, 0x00,  // O
    0x7f, 0x04, 0x08, 0x10, 0x7f, 0x00,  // N
    0x7f, 0x49, 0x49, 0x49, 0x41,        // E
};

static uint16_t find_oled(I2C_HandleTypeDef *i2c)
{
    for (uint16_t address = 0x3c; address <= 0x3d; address++) {
        // STM32 HAL expects the 7-bit address in bits 7:1.
        const uint16_t hal_address = address << 1U;
        if (HAL_I2C_IsDeviceReady(i2c, hal_address, 2, I2C_TIMEOUT_MS) == HAL_OK) {
            return hal_address;
        }
    }
    return 0;
}

static HAL_StatusTypeDef show_title(I2C_HandleTypeDef *i2c, uint16_t address)
{
    uint8_t init[] = {
        OLED_COMMANDS,
        0xae,                         // display off while writing RAM
        0xd5, 0x80,                   // oscillator and clock divide
        0xa8, 0x3f,                   // multiplex ratio for 64 rows
        0xd3, 0x00, 0x40,             // display offset and start line
        0x8d, 0x14,                   // enable the internal charge pump
        0xa1, 0xc8, 0xda, 0x12,       // segment remap, COM direction and arrangement
        0x81, 0x7f, 0xd9, 0xf1,       // contrast and precharge
        0xa4, 0xa6, 0x2e,             // use RAM, normal display, stop scrolling
        0x20, 0x00,                   // horizontal addressing
        0x21, 0, DISPLAY_COLUMNS - 1, // column limits
        0x22, 0, DISPLAY_PAGES - 1,   // page limits
    };
    HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(i2c, address, init, sizeof(init), I2C_TIMEOUT_MS);
    if (status != HAL_OK) {
        return status;
    }

    uint8_t page[1 + DISPLAY_COLUMNS] = { OLED_DATA };
    memcpy(page + 1 + 4, title_pixels, sizeof(title_pixels));
    for (uint8_t row = 0; row < DISPLAY_PAGES; row++) {
        status = HAL_I2C_Master_Transmit(i2c, address, page, sizeof(page), I2C_TIMEOUT_MS);
        if (status != HAL_OK) {
            return status;
        }
        memset(page + 1 + 4, 0, sizeof(title_pixels));
    }

    uint8_t display_on[] = { OLED_COMMANDS, 0xaf };
    status = HAL_I2C_Master_Transmit(i2c, address, display_on, sizeof(display_on), I2C_TIMEOUT_MS);
#ifdef CAPSTONE_ADC_MONITOR
    if (status == HAL_OK) {
        monitor_address = address;
    }
#endif
    return status;
}

void OLED_F01_Run(I2C_HandleTypeDef *i2c, UART_HandleTypeDef *uart)
{
    HAL_Delay(50U);
    const uint16_t address = find_oled(i2c);
    const char *message = "OLED F01: no ACK at 0x3C or 0x3D\r\n";
    if (address != 0U) {
        if (show_title(i2c, address) != HAL_OK) {
            message = "OLED F01: I2C transfer failed after ACK\r\n";
        } else if (address == (0x3cU << 1U)) {
            message = "OLED F01: CAPSTONE sent to 0x3C\r\n";
        } else {
            message = "OLED F01: CAPSTONE sent to 0x3D\r\n";
        }
    }
    HAL_UART_Transmit(uart, (const uint8_t *)message, strlen(message), 100U);
}
