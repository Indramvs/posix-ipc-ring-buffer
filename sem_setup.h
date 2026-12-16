#ifndef SEM_SETUP_H
#define SEM_SETUP_H

#include <semaphore.h>

/* the three semaphores our ring needs. */
typedef struct {
    sem_t *empty;   /* counts free slots  (init SLOTS) */
    sem_t *full;    /* counts filled slots(init 0)     */
    sem_t *mutex;   /* binary lock        (init 1)     */
} sems_t;

/* create=1 -> producer creates+initializes the semaphores.
   create=0 -> consumer just opens the existing named ones. */
sems_t sem_setup(int create);

/* close all three; unlink=1 also removes their names from the system. */
void sem_teardown(sems_t s, int unlink);

#endif
