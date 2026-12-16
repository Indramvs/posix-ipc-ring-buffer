#include "shm_setup.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>       /* O_* constants           */
#include <sys/mman.h>    /* shm_open, mmap          */
#include <sys/stat.h>    /* mode constants          */
#include <unistd.h>      /* ftruncate, close        */

/* Small helper: print the failing call + errno reason, then die. */
static void die(const char *what) {
    perror(what);        /* prints: "what: <human-readable errno>" */
    exit(EXIT_FAILURE);
}

ring_t *shm_setup(int create) {
    int flags = create ? (O_CREAT | O_RDWR) : O_RDWR;

    /* 1. shm_open: get an fd for the named object in /dev/shm */
    int fd = shm_open(SHM_NAME, flags, 0666);
    if (fd == -1) die("shm_open");

    /* 2. ftruncate: only the creator sizes it. A fresh object is 0 bytes;
          mmap on 0 bytes gives you a pointer that segfaults when touched. */
    if (create) {
        if (ftruncate(fd, sizeof(ring_t)) == -1) die("ftruncate");
    }

    /* 3. mmap: map the object into our address space.
          MAP_SHARED is the key flag: writes are visible to other processes.
          (MAP_PRIVATE would give each process a private copy -> useless here.) */
    ring_t *ring = mmap(NULL, sizeof(ring_t),
                        PROT_READ | PROT_WRITE,
                        MAP_SHARED, fd, 0);
    if (ring == MAP_FAILED) die("mmap");

    /* The fd is no longer needed once mapped; the mapping keeps the object alive. */
    close(fd);

    /* Creator initializes the indices. Fresh shm is zero-filled by the kernel,
       so in=out=0 already, but we set it explicitly to be clear. */
    if (create) {
        ring->in = 0;
        ring->out = 0;
    }

    return ring;
}

void shm_teardown(ring_t *ring, int unlink) {
    if (munmap(ring, sizeof(ring_t)) == -1) perror("munmap");
    if (unlink) {
        /* Removes the name from /dev/shm. The object is freed once no
           process has it mapped. Only ONE process should unlink. */
        if (shm_unlink(SHM_NAME) == -1) perror("shm_unlink");
    }
}
