#include "shell.h"
#include <stdint.h>
#include "uart.h"
#include <stdio.h>
#include <string.h>
#include "systick.h"
#include "stm32f411xe.h"

/* Lesson 4. You will need uart_getc(), a line buffer and a table of commands. */

#define LINE_SIZE 32U

static char line[LINE_SIZE];
static uint32_t len;

typedef struct {
    const char * line;
    void (*run)(void);
} commands_t;

void shell_init(void)
{
    /* TODO: print the first prompt */
    len = 0U;
    uart_puts("> ");
}

static void cmd_uptime(void)
{
    uint32_t uptime_sec = millis()/1000;
    printf("\nup %lu s\n", (unsigned long)uptime_sec);
}

static void cmd_reset(void)
{

    printf("\nresetting\n");
    NVIC_SystemReset();
}

static void cmd_help(void);

static const commands_t cmds[] = {
    {"uptime", cmd_uptime},
    {"reset", cmd_reset},
    {"help", cmd_help},
};

static void cmd_help(void)
{
    printf("\n");
    for (size_t i = 0; i < sizeof cmds / sizeof cmds[0]; i++) 
    {
        printf("%s\n", cmds[i].line);
    }
}

static void run_line(void)
{
    for (size_t i = 0; i < sizeof cmds / sizeof cmds[0]; i++) 
    {
        if (strcmp(cmds[i].line, line) == 0)
        {
            cmds[i].run();
            return;
        }
    }
    printf("\nunknown command: %s\n", line);
}

void shell_poll(void)
{
    char c;

    while (uart_getc(&c)) {                      /* until the tray is empty */
        if (c == '\r' || c == '\n') 
        {            /* case 1: Enter */
            if (len > 0U) {
                line[len] = '\0';                /* mark the end of the text */
                run_line();
                len = 0U;                        /* fresh page */
                uart_puts("> ");
            }
        } else if (len < (LINE_SIZE - 1U)) 
        {     /* case 2: there's room */
            line[len] = c;                       /* store */
            len++;                               /* count */
        }                                        /* case 3: full, do nothing */
    }
}
