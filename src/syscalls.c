/* syscalls.c: connect newlib's printf to our UART.
 * newlib-nano calls these "system calls" for file I/O. On bare metal there are
 * no files, so stdout goes to the UART and everything else is a stub. */
#include <errno.h>
#include <sys/stat.h>
#include <stddef.h>
#include "uart.h"

int _write(int fd, const char *buf, int len)
{
    (void)fd;
    uart_write(buf, (size_t)len);
    return len;
}

/* Returning 1 makes newlib treat stdout as a terminal, so it is LINE buffered:
 * each printf ending in \n goes out immediately instead of waiting for a full buffer. */
int _isatty(int fd)              { (void)fd; return 1; }
int _fstat(int fd, struct stat *st) { (void)fd; st->st_mode = S_IFCHR; return 0; }
int _close(int fd)               { (void)fd; errno = EBADF; return -1; }
int _lseek(int fd, int p, int w) { (void)fd; (void)p; (void)w; return 0; }
int _read(int fd, char *b, int n){ (void)fd; (void)b; (void)n; return 0; }
