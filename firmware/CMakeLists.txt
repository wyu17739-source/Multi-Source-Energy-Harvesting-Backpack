cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME capstone_stm32_sim)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})
set_property(TARGET ${CMAKE_PROJECT_NAME} APPEND PROPERTY LINK_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/STM32F103XX_FLASH.ld"
)

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
)

# Add project symbols (macros)
option(CAPSTONE_RENODE_SMOKE "Skip ADC1 initialization for the Renode smoke test" OFF)
option(CAPSTONE_DFU_APP "Build the application for the USB DFU partition" OFF)
option(CAPSTONE_OLED_F01 "Enable the SSD1306 fixed-text test" OFF)
option(CAPSTONE_LED_CONTROL "Control PC13 with single-byte USART1 commands" OFF)
option(CAPSTONE_ADC_MONITOR "Display PCB-04 divider inputs and stream ADC codes" OFF)
if(CAPSTONE_ADC_MONITOR)
    if(NOT CAPSTONE_DFU_APP OR NOT CAPSTONE_OLED_F01 OR NOT CAPSTONE_LED_CONTROL OR CAPSTONE_RENODE_SMOKE)
        message(FATAL_ERROR "Use the AdcMonitor preset with DFU, OLED, LED control and ADC1 enabled")
    endif()
    target_sources(${CMAKE_PROJECT_NAME} PRIVATE Core/Src/adc_monitor.c)
    target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE CAPSTONE_ADC_MONITOR)
endif()
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    $<$<BOOL:${CAPSTONE_RENODE_SMOKE}>:CAPSTONE_RENODE_SMOKE>
    $<$<BOOL:${CAPSTONE_DFU_APP}>:CAPSTONE_DFU_APP>
    $<$<BOOL:${CAPSTONE_OLED_F01}>:CAPSTONE_OLED_F01>
    $<$<BOOL:${CAPSTONE_LED_CONTROL}>:CAPSTONE_LED_CONTROL>
)

if(CAPSTONE_OLED_F01)
    target_sources(${CMAKE_PROJECT_NAME} PRIVATE Core/Src/oled_f01.c)
endif()

if(CAPSTONE_DFU_APP)
    target_link_options(${CMAKE_PROJECT_NAME} PRIVATE
        "LINKER:--defsym=__capstone_flash_offset=0x5000"
    )
    add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O ihex
                $<TARGET_FILE:${CMAKE_PROJECT_NAME}>
                ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.hex
        COMMAND ${CMAKE_OBJCOPY} -I ihex -O binary --gap-fill 0xff
                ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.hex
                ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.bin
        BYPRODUCTS ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.hex
                   ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.bin
        VERBATIM
    )
endif()

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)
