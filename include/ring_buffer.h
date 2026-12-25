#ifndef RING_BUFFER_H
#define RING_BUFFER_H
/* A byte queue for ONE producer and ONE consumer (for example an ISR and main).
 * No hardware in here, so the same file also builds and runs on your PC. */
#include <stdint.h>
#include <stdbool.h>

#define RB_SIZE 64U   /* must be a power of two: 2, 4, 8, 16, ... */

typedef struct {
    uint8_t buf[RB_SIZE];
    volatile uint32_t head;   /* total bytes ever put.   Only the producer writes it. */
    volatile uint32_t tail;   /* total bytes ever taken. Only the consumer writes it. */
} ring_buffer_t;

void rb_init(ring_buffer_t *rb);
uint32_t rb_count(const ring_buffer_t *rb);          /* bytes waiting, 0 to RB_SIZE */
bool rb_put(ring_buffer_t *rb, uint8_t byte);        /* false if full: byte is NOT stored */
bool rb_get(ring_buffer_t *rb, uint8_t *byte);       /* false if empty: *byte is untouched */
#endif
