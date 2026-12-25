/* race_demo.c: a deliberate bug to find, explain and fix in Lesson 2.
 * Remove the call from main() when you are done with it. */
#include <stdio.h>
#include "stm32f411xe.h"
#include "race_demo.h"
#include "critical.h"

#define MAIN_ADDS 2000000UL

static volatile uint32_t s_shared;     /* both main and the ISR add to this */
static volatile uint32_t s_isr_adds;   /* only the ISR writes this one */

void TIM4_IRQHandler(void)
{
    TIM4->SR = ~TIM_SR_UIF;
    s_shared++;
    s_isr_adds++;
}

void race_demo_run(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
    (void)RCC->APB1ENR;
    TIM4->PSC  = 0U;
    TIM4->ARR  = 1999U - 1U;           /* about 50 kHz; an odd length so it lands at varying points */
    TIM4->DIER = TIM_DIER_UIE;
    NVIC_SetPriority(TIM4_IRQn, 3);
    NVIC_EnableIRQ(TIM4_IRQn);
    TIM4->CR1 = TIM_CR1_CEN;

    for (uint32_t i = 0; i < MAIN_ADDS; i++) {
        uint32_t key = critical_enter();
        s_shared++;
        critical_exit(key);
    }

    NVIC_DisableIRQ(TIM4_IRQn);
    TIM4->CR1 = 0U;

    uint32_t expected = MAIN_ADDS + s_isr_adds;
    printf("race demo: expected %lu, got %lu, lost %lu\n",
           (unsigned long)expected, (unsigned long)s_shared,
           (unsigned long)(expected - s_shared));
}
