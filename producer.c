#include "ring.h"
#include "shm_setup.h"
#include "sem_setup.h"

#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>

int main(int argc, char **argv) {
    /* How many items to produce (default 20 for a first visible run). */
    long n = (argc > 1) ? atol(argv[1]) : 20;

    /* Producer is the CREATOR of both the shm and the semaphores. */
    ring_t *ring = shm_setup(1);      /* create + size + init indices */
    sems_t  s    = sem_setup(1);      /* create + init the 3 sems     */

    printf("producer: starting, will produce %ld items\n", n);

    for (long i = 0; i < n; i++) {
        item_t it = { .seq = (int)i, .payload = (int)(i * 10) };

        sem_wait(s.empty);            /* claim a free slot (block if full)  */
        sem_wait(s.mutex);            /* lock the ring                      */

        ring->buf[ring->in] = it;                 /* write into current slot */
        size_t slot = ring->in;
        ring->in = (ring->in + 1) % SLOTS;        /* advance, wrap around    */

        sem_post(s.mutex);            /* unlock                             */
        sem_post(s.full);             /* announce: one more item ready      */

        printf("producer: wrote slot %zu -> {seq=%d,payload=%d}\n",
               slot, it.seq, it.payload);
    }

    printf("producer: done producing %ld items\n", n);

    /* Producer stays owner but does NOT unlink here — consumer needs the
       objects. We'll handle cleanup deliberately later. */
    return 0;
}
