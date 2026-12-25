#ifndef SHELL_H
#define SHELL_H
/* A tiny command line over the UART. Call shell_poll() from the main loop. */
void shell_init(void);
void shell_poll(void);   /* never blocks */
#endif
