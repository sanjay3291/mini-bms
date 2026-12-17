#include <stdio.h>
#include "stm32f411xe.h"
#include "systick.h"
#include "gpio.h"
#include "uart.h"
#include "fault.h"

int main(void)
{
    systick_init_1ms();
    led_init();
    button_init_exti();
    uart_init(115200);
    fault_enable_traps();

    printf("mini-bms M0 up, SYSCLK = %lu Hz\n", (unsigned long)SystemCoreClock);

    uint32_t period_ms = 500U;
    uint32_t last = millis();

    for (;;) {
        if (button_take_press()) {
            period_ms = (period_ms == 500U) ? 100U : 500U;
            printf("button: blink period %lu ms\n", (unsigned long)period_ms);
        }
        if ((millis() - last) >= period_ms) {
            last += period_ms;
            led_toggle();
        }
    }
}
