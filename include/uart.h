#ifndef UART_H
#define UART_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
void uart_init(uint32_t baud);
void uart_putc(char c);
void uart_write(const char *buf, size_t len);
void uart_puts(const char *s);
void uart_put_hex32(uint32_t v);
void uart_rx_init(void);
bool uart_getc(char *c);
uint32_t uart_rx_dropped(void);
uint32_t uart_rx_overruns(void);
#endif
