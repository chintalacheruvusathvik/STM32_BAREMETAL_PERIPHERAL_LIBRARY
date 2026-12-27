/*
 * ring.c
 *
 *  Created on: 27-Dec-2026
 *      Author: SATHVIK
 */

/* ring.c - a ring buffer for one writer and one reader */
#include "ring.h"

uint32_t ring_put(ring_t *ring, char c)
{
    uint32_t next = (ring->head + 1U) % RING_SIZE;

    if (next == ring->tail) {
        return 0U;                      /* full */
    }
    ring->data[ring->head] = c;         /* 1. the character first      */
    ring->head = next;                  /* 2. then say that it's there */
    return 1U;
}

uint32_t ring_get(ring_t *ring, char *c)
{
    if (ring->tail == ring->head) {
        return 0U;                      /* empty */
    }
    *c = ring->data[ring->tail];
    ring->tail = (ring->tail + 1U) % RING_SIZE;
    return 1U;
}
