/* startup.c: vector table and reset handler, written in C (no assembly file). */
#include <stdint.h>
#include "stm32f411xe.h"

/* Symbols defined by the linker script */
extern uint32_t _estack;
extern uint32_t _sidata, _sdata, _edata;   /* .data: load address in flash, start/end in RAM */
extern uint32_t _sbss, _ebss;              /* .bss: start/end in RAM */

int main(void);
void SystemInit(void);

void Reset_Handler(void);
void Default_Handler(void);

/* Core exception handlers. "weak" + "alias" means: if no other file defines
 * this function, use Default_Handler instead. Define the real one anywhere
 * and the linker picks yours. */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));

/* Peripheral interrupt handlers used so far */
void USART2_IRQHandler(void)   __attribute__((weak, alias("Default_Handler")));
void EXTI15_10_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

#define NUM_IRQS  (SPI5_IRQn + 1)          /* 86 peripheral interrupts on the F411 */
#define VEC(irq)  (16 + (irq))             /* peripheral IRQ n sits at table index 16 + n */

typedef void (*vector_t)(void);

/* The vector table. "used" stops the compiler dropping it; the section name
 * matches KEEP(*(.isr_vector)) in the linker script, which puts it at 0x08000000. */
__attribute__((section(".isr_vector"), used))
const vector_t vector_table[16 + NUM_IRQS] = {
    [0 ... 16 + NUM_IRQS - 1] = Default_Handler,   /* GCC range initializer: fill everything first */
    [0]  = (vector_t)&_estack,                     /* word 0: initial stack pointer */
    [1]  = Reset_Handler,                          /* word 1: reset vector */
    [2]  = NMI_Handler,
    [3]  = HardFault_Handler,
    [4]  = MemManage_Handler,
    [5]  = BusFault_Handler,
    [6]  = UsageFault_Handler,
    [7 ... 10] = 0,                                /* reserved */
    [11] = SVC_Handler,
    [12] = DebugMon_Handler,
    [13] = 0,                                      /* reserved */
    [14] = PendSV_Handler,
    [15] = SysTick_Handler,
    [VEC(USART2_IRQn)]       = USART2_IRQHandler,
    [VEC(EXTI15_10_IRQn)]    = EXTI15_10_IRQHandler,
    [VEC(TIM4_IRQn)]         = TIM4_IRQHandler,
    [VEC(DMA2_Stream0_IRQn)] = DMA2_Stream0_IRQHandler,
};

void Reset_Handler(void)
{
    /* TODO 1: copy the initial values of initialized globals (.data) from their
     *         load address in flash (_sidata) to RAM (_sdata up to _edata).
     *         Use uint32_t pointers; the linker script aligns both ends to 4 bytes. */

    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while(dst < &_edata)
    {
        *dst = *src;
        dst++;
        src++;
    }

    /* TODO 2: zero the .bss section (_sbss up to _ebss). */

    uint32_t *lbss = &_sbss; 

    while(lbss < &_ebss)
    {
        *lbss = 0u;
        lbss++;
    }


    /* 3. Early system setup: FPU access, then clocks (see system_clock.c). */
    SystemInit();

    /* 4. (C++ only, from M11) call __libc_init_array() here to run constructors. */

    main();

    /* main() should never return on bare metal. If it does, stop here. */
    for (;;) { }
}

void Default_Handler(void)
{
    /* An interrupt fired that has no handler. Stop where the debugger can see it.
     * Tip: read SCB->ICSR (VECTACTIVE field) to find out which one. */
    for (;;) { }
}
