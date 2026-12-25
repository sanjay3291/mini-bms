#include "stm32f411xe.h"
#include "timer.h"

/* Lesson 5. The register setup is given and explained. You choose the numbers
 * and write the duty function: look for TODO.
 *
 * Both timers count at 100 MHz before the prescaler: APB1 runs at 50 MHz, and
 * because its divider isn't 1, the timers on it get twice that. */

/* TODO (Task 5.1): PSC and ARR for a 1 kHz PWM, and for one trigger every 1 ms */
#define PWM_PSC   0U
#define PWM_ARR   0U
#define TRIG_PSC  0U
#define TRIG_ARR  0U

/* ---- Setup, given ---- */

void led_pwm_init(void)
{
    /* Clocks first: a peripheral without a clock ignores every write. */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    (void)RCC->APB1ENR;                               /* short wait until the clock is on */

    /* Hand pin PA5 over to TIM2 channel 1 (AF1 in the datasheet's table). */
    GPIOA->AFR[0] &= ~GPIO_AFRL_AFSEL5;
    GPIOA->AFR[0] |= (1UL << GPIO_AFRL_AFSEL5_Pos);
    GPIOA->MODER &= ~GPIO_MODER_MODER5;
    GPIOA->MODER |= GPIO_MODER_MODER5_1;              /* 10 = alternate function */

    /* The rhythm. */
    TIM2->PSC = PWM_PSC;
    TIM2->ARR = PWM_ARR;
    TIM2->CCR1 = 0U;                                  /* start at 0 % */

    /* Channel 1: an output (CC1S = 00), PWM mode 1 (OC1M = 110: on while CNT < CCR1).
     * OC1PE: a new CCR1 value waits for the next period, so no pulse is cut in half. */
    TIM2->CCMR1 &= ~(TIM_CCMR1_CC1S | TIM_CCMR1_OC1M);
    TIM2->CCMR1 |= TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1PE;
    TIM2->CCER |= TIM_CCER_CC1E;                      /* let the channel drive its pin */

    TIM2->EGR = TIM_EGR_UG;                           /* load PSC now, not after the first period */
    TIM2->CR1 |= TIM_CR1_ARPE | TIM_CR1_CEN;          /* same protection for ARR, then go */
}

void timer_adc_trigger_start(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    (void)RCC->APB1ENR;

    TIM3->PSC = TRIG_PSC;
    TIM3->ARR = TRIG_ARR;
    TIM3->EGR = TIM_EGR_UG;                           /* load PSC now */

    TIM3->CR2 &= ~TIM_CR2_MMS;
    TIM3->CR2 |= TIM_CR2_MMS_1;                       /* 010: send every update out as TRGO */
    TIM3->CR1 |= TIM_CR1_CEN;                         /* no interrupt: the ADC listens to TRGO */
}

/* ---- Yours ---- */

void led_pwm_set_percent(uint32_t percent)
{
    /* TODO (Task 5.2): decide what to do above 100, turn percent into counts,
     * and write the result to TIM2->CCR1. It must still work if PWM_ARR changes. */
    (void)percent;
}
