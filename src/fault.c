/* fault.c: HardFault handler that prints the stacked exception frame. */
#include <stdint.h>
#include "stm32f411xe.h"
#include "uart.h"
#include "fault.h"

void fault_enable_traps(void)
{
    SCB->CCR |= SCB_CCR_DIV_0_TRP_Msk;   /* integer divide by zero faults instead of returning 0 */
}

/* On exception entry the core pushes r0-r3, r12, lr, pc, xpsr onto the stack
 * that was in use (MSP or PSP). Bit 2 of EXC_RETURN (in lr) says which. */
__attribute__((naked)) void HardFault_Handler(void)
{
    __asm volatile(
        "tst lr, #4      \n"
        "ite eq          \n"
        "mrseq r0, msp   \n"
        "mrsne r0, psp   \n"
        "b hardfault_report \n");
}

static void print_reg(const char *name, uint32_t v)
{
    uart_puts(name);
    uart_puts(" = ");
    uart_put_hex32(v);
    uart_puts("\n");
}

/* "used" so the linker keeps it: it is only referenced from inline assembly. */
__attribute__((used)) void hardfault_report(uint32_t *frame)
{
    uart_puts("\n*** HardFault ***\n");
    print_reg("r0  ", frame[0]);
    print_reg("r1  ", frame[1]);
    print_reg("r2  ", frame[2]);
    print_reg("r3  ", frame[3]);
    print_reg("r12 ", frame[4]);
    print_reg("lr  ", frame[5]);
    print_reg("pc  ", frame[6]);   /* the instruction that faulted (usually) */
    print_reg("xpsr", frame[7]);
    print_reg("CFSR", SCB->CFSR);  /* which fault: UFSR | BFSR | MMFSR */
    print_reg("HFSR", SCB->HFSR);  /* FORCED bit = escalated from another fault */
    print_reg("MMAR", SCB->MMFAR);
    print_reg("BFAR", SCB->BFAR);
    __BKPT(0);                     /* stop here if a debugger is attached */
    for (;;) { }
}
