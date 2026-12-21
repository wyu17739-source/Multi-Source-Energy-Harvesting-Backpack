# PCB-04 Rev A · AdcMonitor

This directory contains the STM32F103C8T6 monitoring application used in **EXP-04 F02**. The application estimates four voltages and displays them on an SSD1306 OLED. It does not control the charge path or measure current, power or battery state of charge.

## What was verified

| Record | Observation | Limit |
| --- | --- | --- |
| F01 · E026–E028 | The earlier display and LED tests confirmed OLED operation and bidirectional USART1 communication. | These tests covered the earlier firmware. |
| F02 · E029 | The 18 December 2026 DFU readback matched the application image. The board started after a power cycle. | The image identifies the build used for this test. |
| F02 · E030–E031 | With J1–J4 open, one OLED photograph showed 0.13, 0.01, 0.00 and 0.00 V in row order. | Open inputs supply no known reference. Four-channel accuracy and live source tracking remain unverified. |

The diagnostic output is part of the archived application. This release adds no serial acquisition experiment or PC dashboard.

## Signal path

| OLED row | PCB input | MCU pin | ADC1 channel | Nominal voltage multiplier |
| --- | --- | --- | ---: | ---: |
| SOLAR | J1 · SOLAR_RAW | PA0 | 0 | 6.6 |
| CRANK | J2 · CRANK_RECT | PA3 | 3 | 11 |
| BAT | J3 · BAT_PROT | PB0 | 8 | 2.0 |
| BOOST | J4 · SYS_5V | PA1 | 1 | 2.2 |

The independent piezoelectric experiment has no connection to PCB-04. BOOST reads the system rail upstream of the USB output fuse.

[Main loop](Core/Src/main.c) → [ADC acquisition and scaling](Core/Src/adc_monitor.c) → [OLED row rendering](Core/Src/oled_f01.c).

The loop updates one row at a time, at least 100 ms apart. Each channel therefore updates about once every 400 ms. The ADC discards the first conversion after changing channels and averages the next 16. The estimate uses the unrounded mean and a nominal 3.30 V reference.

```text
Vin = mean_code × 3.30 V × multiplier / 4095
```

The diagnostic stream reports a rounded mean. A saturated conversion yields `SAT`, and an acquisition failure yields `ERR`. Both cases leave the numeric fields unavailable. The ADC's startup self-calibration does not establish the accuracy of the complete divider and reference chain.

## Rebuild offline

On Windows, extract or clone the repository into a short path such as `D:\Capstone`. Deeply nested directories can exceed the toolchain's object path limit. If CMake warns about this limit, start from a fresh extraction at a shorter path before configuring the build.

Use the complete STM32CubeF1 **v1.8.7** package from STMicroelectronics. Set `STM32CUBE_F1_ROOT` to the extracted directory containing `Drivers/`. The [CubeMX configuration](capstone_stm32_sim.ioc) records CubeMX 6.17.0. Regeneration is unnecessary for this build.

The verified Windows toolchain used Arm GNU Toolchain 14.2.Rel1 (GCC 14.2.1), CMake 4.4.4 and Ninja 1.13.2. Make those tools available on the command search path. Run the following in this directory in PowerShell, adjusting the package location if needed.

```powershell
$env:STM32CUBE_F1_ROOT = Join-Path $HOME 'STM32Cube/Repository/STM32Cube_FW_F1_V1.8.7'
cmake --preset AdcMonitor
cmake --build --preset AdcMonitor
Get-FileHash -Algorithm SHA256 build/AdcMonitor/capstone_stm32_sim.bin
```

The offline rebuild produced **13,548 bytes**, matching the archived F02 application image byte for byte. Its SHA-256 digest is

```text
cb67c2108c644da7658968669a4fe469c6129ca7ca228a1b3eb71150ab6bd753
```

Other toolchain versions may produce a different image. The application starts at `0x08005000` and assumes a separate bootloader in the first 20 KiB of Flash. This is an application-only source export. The build commands do not connect to a device.

## Source and notices

The application source and [linker script](STM32F103XX_FLASH.ld) retain the original notices. [CMake integration](cmake/stm32cubemx/CMakeLists.txt) was adjusted to read the HAL, CMSIS, startup assembly and system initialization directly from the external SDK. The SDK, bootloader, programming scripts and build products are excluded.

STM32CubeF1 v1.8.7 lists the STM32F1 HAL under BSD-3-Clause and CMSIS and CMSIS Device under Apache-2.0. Consult the SDK's `License.md` and `Package_license.md` for the component terms. STMicroelectronics retains its rights in the generated files and templates. These component notices do not grant a repository-wide license.
