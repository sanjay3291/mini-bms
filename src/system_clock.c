/* system_clock.c: FPU enable and 100 MHz clock tree from HSI through the PLL. */
#include "stm32f411xe.h"
#include "system_clock.h"
#include "board.h"

uint32_t SystemCoreClock = 16000000UL;   /* CMSIS global; HSI after reset */

void SystemInit(void)
{
    /* TODO: give the core full access to the FPU by setting the CP10 and CP11
     * fields in SCB->CPACR (PM0214, section on the coprocessor access control
     * register), then __DSB(); __ISB();.
     * Question for your log: what happens on the first float instruction if you skip this? */

    system_clock_init_100mhz();
}

void system_clock_init_100mhz(void)
{
    /* TODO: bring SYSCLK to 100 MHz from the 16 MHz HSI through the main PLL.
     * Find every number in RM0383 and the datasheet yourself, then compare
     * with the lesson doc. Suggested order:
     *   1. Enable the PWR clock and select voltage regulator scale 1 (PWR->CR VOS).
     *   2. Set the flash wait states for 100 MHz at 3.3 V (FLASH->ACR LATENCY),
     *      plus prefetch and caches. Read back until it sticks. Why BEFORE speeding up?
     *   3. Set the AHB, APB1 and APB2 prescalers. What is APB1's maximum frequency?
     *   4. Configure RCC->PLLCFGR (source HSI, M, N, P, Q) with the PLL off,
     *      then turn the PLL on and wait for PLLRDY.
     *      Constraints: PLL input 1-2 MHz (2 MHz recommended), VCO 100-432 MHz.
     *   5. Wait for PWR->CSR VOSRDY.
     *   6. Switch RCC->CFGR SW to the PLL and wait until SWS confirms it.
     * Then set SystemCoreClock = HCLK_HZ; */
}
