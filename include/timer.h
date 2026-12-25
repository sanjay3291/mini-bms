#ifndef TIMER_H
#define TIMER_H
#include <stdint.h>
void led_pwm_init(void);                      /* TIM2 channel 1 drives LD2 (PA5) at 1 kHz */
void led_pwm_set_percent(uint32_t percent);   /* 0 to 100 */
void timer_adc_trigger_start(void);           /* TIM3: one TRGO pulse every 1 ms */
#endif
