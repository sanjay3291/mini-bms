#include "stm32f411xe.h"
#include "uart.h"
#include "board.h"
#include "ring_buffer.h"

static ring_buffer_t rb;
static volatile uint32_t buffer_full_cnt = 0U;
static volatile uint32_t uart_dr_overrun_cnt = 0U;

void uart_init(uint32_t baud)
{
    /* TODO:
     *  1. Enable the GPIOA and USART2 clocks.
     *  2. PA2 and PA3: alternate function mode, AF7 (GPIOA->MODER and AFR[0]).
     *     Check AF7 = USART2 in the datasheet's alternate function table.
     *  3. Baud rate: with OVER8 = 0, what goes in BRR for 115200 baud at PCLK1 = 50 MHz?
     *  4. Enable the transmitter, receiver and the USART itself in CR1. */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    (void)RCC->APB1ENR;

    GPIOA->MODER &= ~(GPIO_MODER_MODER2 | GPIO_MODER_MODER3);
    GPIOA->MODER |=  (GPIO_MODER_MODER2_1 | GPIO_MODER_MODER3_1);

    GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL2 | GPIO_AFRL_AFSEL3);
    GPIOA->AFR[0] |=  (7UL << GPIO_AFRL_AFSEL2_Pos) | (7UL << GPIO_AFRL_AFSEL3_Pos);

    USART2->BRR = (PCLK1_HZ + (baud / 2U)) / baud;

    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

void uart_putc(char c)
{
    /* TODO: wait until TXE says the data register is empty, then write c to DR. */
    while ((USART2->SR & USART_SR_TXE) == 0U) { }
    USART2->DR = (uint8_t)c;
}

void uart_write(const char *buf, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            uart_putc('\r');   /* terminals expect CR LF */
        }
        uart_putc(buf[i]);
    }
}

void uart_puts(const char *s)
{
    while (*s) {
        uart_write(s++, 1);
    }
}

void uart_put_hex32(uint32_t v)
{
    static const char hex[] = "0123456789ABCDEF";
    uart_puts("0x");
    for (int shift = 28; shift >= 0; shift -= 4) {
        uart_putc(hex[(v >> shift) & 0xFU]);
    }
}

void uart_rx_init(void)
{
    rb_init(&rb);

    USART2->CR1 |= USART_CR1_RXNEIE;

    NVIC_SetPriority(USART2_IRQn, 2);
    NVIC_EnableIRQ(USART2_IRQn);
}

void USART2_IRQHandler(void)
{
    uint32_t status = USART2->SR;
    uint8_t byte = USART2->DR;

    if ((status & USART_SR_ORE) != 0U)
    {
        uart_dr_overrun_cnt++;
    }

    if ((status & USART_SR_RXNE) != 0U)
    {
        bool put_success = rb_put(&rb, byte);

        if (!put_success)
        {
            buffer_full_cnt++;
        }
    }
}

bool uart_getc(char *c)
{
    uint8_t byte;
    bool get_success = rb_get(&rb, &byte);
    if (get_success)
    {
        *c = byte;
        return true;
    }
    else
    {
        return false;
    }
}

uint32_t uart_rx_dropped(void)
{
    return buffer_full_cnt;
}

uint32_t uart_rx_overruns(void)
{
    return uart_dr_overrun_cnt;
}
