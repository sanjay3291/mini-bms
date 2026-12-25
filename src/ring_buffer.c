#include "ring_buffer.h"

/* Lesson 3. Read the promises in ring_buffer.h first: each comment there is a rule. */

void rb_init(ring_buffer_t *rb)
{
    /* TODO */
    rb->head = 0U;
    rb->tail = 0U;
}

uint32_t rb_count(const ring_buffer_t *rb)
{
    /* TODO */
    uint32_t count = 0U;
    count = rb->head - rb->tail;
    return count;
}

bool rb_put(ring_buffer_t *rb, uint8_t byte)
{
    /* TODO */
    if(rb_count(rb) == RB_SIZE)
    {
        return false;
    }

    rb->buf[rb->head & (RB_SIZE - 1U)] = byte;
    rb->head++;
    return true;
}

bool rb_get(ring_buffer_t *rb, uint8_t *byte)
{
    /* TODO */
    if(rb_count(rb) == 0U)
    {
        return false;
    }
    *byte = rb->buf[rb->tail & (RB_SIZE - 1U)];
    rb->tail++;
    return true;
}
