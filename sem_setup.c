#include "sem_setup.h"
#include "ring.h"        /* SLOTS, SEM_* names */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>

static void die(const char *what) { perror(what); exit(EXIT_FAILURE); }

sems_t sem_setup(int create) {
    sems_t s;
    if (create) {
        /* O_CREAT with an initial value. empty starts full of free slots,
           full starts at 0 items, mutex starts unlocked (=1). */
        s.empty = sem_open(SEM_EMPTY, O_CREAT, 0666, SLOTS);
        s.full  = sem_open(SEM_FULL,  O_CREAT, 0666, 0);
        s.mutex = sem_open(SEM_MUTEX, O_CREAT, 0666, 1);
    } else {
        /* Consumer opens existing ones — no value argument. */
        s.empty = sem_open(SEM_EMPTY, 0);
        s.full  = sem_open(SEM_FULL,  0);
        s.mutex = sem_open(SEM_MUTEX, 0);
    }
    if (s.empty == SEM_FAILED) die("sem_open empty");
    if (s.full  == SEM_FAILED) die("sem_open full");
    if (s.mutex == SEM_FAILED) die("sem_open mutex");
    return s;
}

void sem_teardown(sems_t s, int unlink) {
    sem_close(s.empty);
    sem_close(s.full);
    sem_close(s.mutex);
    if (unlink) {
        sem_unlink(SEM_EMPTY);
        sem_unlink(SEM_FULL);
        sem_unlink(SEM_MUTEX);
    }
}
