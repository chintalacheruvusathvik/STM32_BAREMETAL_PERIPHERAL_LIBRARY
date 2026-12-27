#ifndef RING_H_
#define RING_H_

#include <stdint.h>

#define RING_SIZE 64U               /* holds 63: one slot always stays empty */

typedef struct {
    volatile uint32_t head;         /* next slot to write */
    volatile uint32_t tail;         /* next slot to read  */
    volatile char     data[RING_SIZE];
} ring_t;

uint32_t ring_put(ring_t *ring, char c);        /* 1 = stored, 0 = full   */
uint32_t ring_get(ring_t *ring, char *c);       /* 1 = got one, 0 = empty */

#endif /* RING_H_ */
