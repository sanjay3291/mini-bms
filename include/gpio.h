#ifndef GPIO_H
#define GPIO_H
#include <stdint.h>
#include <stdbool.h>
void led_init(void);
void led_toggle(void);
void button_init_exti(void);
bool button_take_press(void);   /* true once per debounced press */
#endif
