cmake_minimum_required(VERSION 3.20)
project(mini_bms C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Cortex-M4F with single-precision hardware FPU
set(CPU_FLAGS -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)

add_executable(mini_bms.elf
    src/startup.c
    src/system_clock.c
    src/systick.c
    src/gpio.c
    src/uart.c
    src/fault.c
    src/syscalls.c
    src/main.c
    src/critical.c
    src/race_demo.c
    src/ring_buffer.c
    src/shell.c
    src/timer.c
    src/adc.c
    src/spi.c
    src/i2c.c
)

target_include_directories(mini_bms.elf PRIVATE
    include
    external/cmsis_device_f4/Include
    external/CMSIS_6/CMSIS/Core/Include
)

target_compile_definitions(mini_bms.elf PRIVATE STM32F411xE)

target_compile_options(mini_bms.elf PRIVATE
    ${CPU_FLAGS}
    -Wall -Wextra -Wno-override-init
    -ffunction-sections -fdata-sections
    -g3 -Og
)

target_link_options(mini_bms.elf PRIVATE
    ${CPU_FLAGS}
    -T${CMAKE_SOURCE_DIR}/linker/stm32f411re.ld
    -nostartfiles
    --specs=nano.specs --specs=nosys.specs
    -Wl,--gc-sections
    -Wl,-Map=${CMAKE_BINARY_DIR}/mini_bms.map
    -Wl,--print-memory-usage
)

add_custom_command(TARGET mini_bms.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex   mini_bms.elf mini_bms.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary mini_bms.elf mini_bms.bin
    COMMAND ${CMAKE_SIZE} mini_bms.elf
)

# "cmake --build build --target flash" programs the board through the on-board ST-LINK
add_custom_target(flash
    COMMAND openocd -f interface/stlink.cfg -f target/stm32f4x.cfg
            -c "program mini_bms.elf verify reset exit"
    DEPENDS mini_bms.elf
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)
