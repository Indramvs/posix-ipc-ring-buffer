#include "ring.h"
#include "shm_setup.h"
#include "sem_setup.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <semaphore.h>

int main(int argc, char **argv) {
    long n = (argc > 1) ? atol(argv[1]) : 20;

    ring_t *ring = shm_setup(0);
    sems_t  s    = sem_setup(0);
    int id = (int)getpid();

    for (long i = 0; i < n; i++) {
        sem_wait(s.full);             /* claim an item                 */
        sem_wait(s.mutex);            /* lock                          */

        item_t it = ring->buf[ring->out];
        ring->out = (ring->out + 1) % SLOTS;

        sem_post(s.mutex);            /* unlock                        */
        sem_post(s.empty);            /* free the slot                 */

        /* Print seq consumed + which consumer got it. One line per item. */
        printf("%d %d\n", it.seq, id);
    }

    shm_teardown(ring, 0);
    sem_teardown(s, 0);
    return 0;
}
