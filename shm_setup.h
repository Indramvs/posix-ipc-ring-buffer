#ifndef SHM_SETUP_H
#define SHM_SETUP_H

#include "ring.h"

/* create=1 -> producer creates & sizes the segment.
   create=0 -> consumer just opens an existing one.
   Returns a pointer to the shared ring_t, or exits on failure. */
ring_t *shm_setup(int create);

/* Cleanup: unmap, and (if unlink=1) remove the named object from /dev/shm. */
void shm_teardown(ring_t *ring, int unlink);

#endif
