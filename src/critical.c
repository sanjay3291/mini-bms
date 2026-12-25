#include "stm32f411xe.h"
#include "critical.h"

uint32_t critical_enter(void)
{
    /* TODO (Lesson 2): remember whether interrupts were on, turn them off,
     * and return what you remembered. */
    
    uint32_t key = __get_PRIMASK();

    __disable_irq();

    return key;
}

void critical_exit(uint32_t key)
{
    /* TODO (Lesson 2): put the interrupt state back to what it was. */
    __set_PRIMASK(key);
}
