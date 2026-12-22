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
    SCB->CPACR |= (3UL << 20) | (3UL << 22);
    __DSB();
    __ISB();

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

    RCC->APB1ENR |= RCC_APB1ENR_PWREN;    /* turn on PWR's clock */
    (void)RCC->APB1ENR;                   /* read it back: gives the clock time to start */
    PWR->CR |= (3UL << PWR_CR_VOS_Pos);   /* VOS = 0b11 = scale 1 */

    FLASH->ACR = FLASH_ACR_LATENCY_3WS | FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN;
    while ((FLASH->ACR & FLASH_ACR_LATENCY) != FLASH_ACR_LATENCY_3WS) { }

    RCC->CFGR &= ~RCC_CFGR_PPRE1;
    RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;

    RCC->PLLCFGR = (8UL   << RCC_PLLCFGR_PLLM_Pos)    /* divide by 8 */
             | (100UL << RCC_PLLCFGR_PLLN_Pos)    /* multiply by 100 */
             | (0UL   << RCC_PLLCFGR_PLLP_Pos)    /* code 0 means divide by 2 */
             | (4UL   << RCC_PLLCFGR_PLLQ_Pos)    /* USB output, unused */
             | RCC_PLLCFGR_PLLSRC_HSI;            /* input = HSI */
    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY)){}

    while (!(PWR->CSR & PWR_CSR_VOSRDY)){}

    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL){}

    SystemCoreClock = HCLK_HZ;
}
