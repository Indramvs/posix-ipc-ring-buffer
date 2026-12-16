# Build both programs with one command: make
# Clean up binaries and leftover shm/sem objects with: make clean

CC     = gcc
CFLAGS = -Wall -Wextra -O2
LDLIBS = -lrt              # POSIX realtime lib: shm_open, sem_open live here

COMMON = shm_setup.c sem_setup.c

all: producer consumer

producer: producer.c $(COMMON)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

consumer: consumer.c $(COMMON)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

clean:
	rm -f producer consumer
	rm -f /dev/shm/myring /dev/shm/sem.myring_* 2>/dev/null || true

.PHONY: all clean
