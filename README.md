# mini-bms, milestone M0

Bare-metal bring-up for the Nucleo-F411RE: own startup code and linker script,
100 MHz clock, SysTick, LED, button interrupt, UART printf and a HardFault reporter.

## First-time setup (once)

```
git init
git submodule add https://github.com/STMicroelectronics/cmsis_device_f4 external/cmsis_device_f4
git submodule add https://github.com/ARM-software/CMSIS_6 external/CMSIS_6
```

## Build, flash, debug

```
cmake -S . -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake
cmake --build build
cmake --build build --target flash
```

Debug in VS Code with the Cortex-Debug extension (F5); it stops at `Reset_Handler`.
Serial console: the ST-LINK virtual COM port at 115200 8N1.

## Layout

| Path | What it is |
| --- | --- |
| `linker/stm32f411re.ld` | Memory map and section placement |
| `src/startup.c` | Vector table and `Reset_Handler` |
| `src/system_clock.c` | FPU enable and 100 MHz clock tree |
| `src/systick.c` | 1 ms tick, `millis()`, `delay_ms()` |
| `src/gpio.c` | LED (PA5) and button EXTI (PC13) |
| `src/uart.c`, `src/syscalls.c` | USART2 driver and printf hook |
| `src/fault.c` | HardFault handler that prints the stacked frame |
