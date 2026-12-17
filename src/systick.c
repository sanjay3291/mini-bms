#include "stm32f411xe.h"
#include "systick.h"

static volatile uint32_t s_ms;   /* volatile: written in an ISR, read in main */

void systick_init_1ms(void)
{
    /* TODO: configure SysTick for a 1 ms interrupt using the processor clock:
     * LOAD, VAL and CTRL (CLKSOURCE, TICKINT, ENABLE). PM0214 describes SysTick.
     * Why is it (cycles - 1) in LOAD? */
}

void SysTick_Handler(void)
{
    s_ms++;
}

uint32_t millis(void)
{
    return s_ms;   /* 32-bit aligned read is atomic on Cortex-M4 */
}

void delay_ms(uint32_t ms)
{
    uint32_t start = millis();
    while ((millis() - start) < ms) { }   /* unsigned subtraction handles wraparound */
}
