#ifndef RING_H
#define RING_H

#include <stddef.h>

/* Names for the POSIX objects. Leading '/' is required by shm_open/sem_open. */
#define SHM_NAME   "/myring"
#define SEM_EMPTY  "/myring_empty"
#define SEM_FULL   "/myring_full"
#define SEM_MUTEX  "/myring_mutex"

#define SLOTS      1024        /* number of slots in the ring (N)      */

/* One item in the buffer. Keep it plain-old-data so it copies safely
   across processes (no pointers into private memory!). */
typedef struct {
    int  seq;                  /* sequence number, for validation      */
    int  payload;              /* the actual data                      */
} item_t;

/* This whole struct lives INSIDE shared memory. Both processes mmap it
   and see the same in/out indices and the same buf[]. */
typedef struct {
    size_t in;                 /* next slot producer writes            */
    size_t out;                /* next slot consumer reads             */
    item_t buf[SLOTS];         /* the ring itself                      */
} ring_t;

#endif /* RING_H */
