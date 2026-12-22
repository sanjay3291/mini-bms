#include "stm32f411xe.h"
#include "gpio.h"
#include "board.h"
#include "systick.h"

static volatile bool s_pressed;
static volatile uint32_t s_last_edge_ms;

void led_init(void)
{
    /* TODO: enable the GPIOA clock, then make PA5 a push-pull output
     * (MODER bits for pin 5 = 01, OTYPER bit 5 = 0). */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    (void)RCC->AHB1ENR;

    GPIOA->MODER &= ~GPIO_MODER_MODER5;
    GPIOA->MODER |= GPIO_MODER_MODER5_0;

    GPIOA->OTYPER &= ~GPIO_OTYPER_OT5;

}

void led_toggle(void)
{
    /* TODO: toggle PA5. Then try BSRR instead of ODR and note why BSRR is safer. */

    if (GPIOA->ODR & GPIO_ODR_OD5)
    {
        GPIOA->BSRR = GPIO_BSRR_BR5;  
    }
    else
    {
        GPIOA->BSRR = GPIO_BSRR_BS5;
    }
}

void button_init_exti(void)
{
    /* TODO:
     *  1. Enable the GPIOC and SYSCFG clocks.
     *  2. Make PC13 an input (the board has an external pull-up).
     *  3. Route PC13 to EXTI line 13 with SYSCFG->EXTICR[?]. Which index and bits?
     *  4. Falling-edge trigger (the button is active low) and unmask line 13.
     *  5. Set a priority and enable EXTI15_10_IRQn in the NVIC. */

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
    (void)RCC->APB2ENR;

    GPIOC->MODER &= ~GPIO_MODER_MODER13;
    
    SYSCFG->EXTICR[3] &= ~SYSCFG_EXTICR4_EXTI13;
    SYSCFG->EXTICR[3] |=  SYSCFG_EXTICR4_EXTI13_PC;

    EXTI->FTSR |= EXTI_FTSR_TR13;
    EXTI->IMR  |= EXTI_IMR_MR13;

    NVIC_SetPriority(EXTI15_10_IRQn, 5);
    NVIC_EnableIRQ(EXTI15_10_IRQn);
}

void EXTI15_10_IRQHandler(void)
{
    /* TODO: check the pending bit for line 13 in EXTI->PR, clear it
     * (it is write-1-to-clear), and set s_pressed if more than 50 ms passed
     * since the last edge (use millis() and s_last_edge_ms).
     * What happens if you forget to clear the pending bit? Try it. */

     if (EXTI->PR & EXTI_PR_PR13) 
     {
        EXTI->PR = EXTI_PR_PR13;

        uint32_t now = millis();
        if ((now - s_last_edge_ms) > 50U) {
            s_pressed = true;
        }
        s_last_edge_ms = now;
    }
}

bool button_take_press(void)
{
    if (s_pressed) {
        s_pressed = false;   /* fine here: only main clears it, only the ISR sets it */
        return true;
    }
    return false;
}
