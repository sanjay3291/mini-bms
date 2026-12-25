#ifndef CRITICAL_H
#define CRITICAL_H
#include <stdint.h>
/* Protects a few lines of code from every interrupt.
 *   uint32_t key = critical_enter();
 *   ...touch the shared data...
 *   critical_exit(key);
 * Calls may be nested. Keep the protected part very short. */
uint32_t critical_enter(void);
void critical_exit(uint32_t key);
#endif
