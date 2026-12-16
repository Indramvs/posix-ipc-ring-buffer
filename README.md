# POSIX IPC Ring Buffer

A bounded producer–consumer queue shared between **separate processes**, built on POSIX shared memory and named semaphores in C.

One producer writes items into a circular buffer that lives in shared memory. Any number of consumer processes read from it concurrently. Three semaphores keep it correct: no item is lost, and no item is read twice.

## How it works

```
 producer ──► [ ring buffer in /dev/shm/myring ] ──► consumer 1
                  in ─►   1024 slots   ─► out      ──► consumer 2
                                                   ──► consumer 3
```

**Shared memory** (`shm_setup.c`)
- `shm_open("/myring")` creates a named object under `/dev/shm`.
- The producer sizes it with `ftruncate` to `sizeof(ring_t)`.
- Both sides `mmap` it with `MAP_SHARED`, so they see the same `in`/`out` indices and the same `buf[]`.
- `ring_t` holds only plain data (no pointers), so it is valid in every process's address space.

**Semaphores** (`sem_setup.c`): the classic bounded-buffer solution with three named semaphores.

| Semaphore | Starts at | Meaning |
|---|---|---|
| `/myring_empty` | 1024 (`SLOTS`) | free slots; the producer waits on it |
| `/myring_full` | 0 | filled slots; consumers wait on it |
| `/myring_mutex` | 1 | lock protecting `in` / `out` |

```c
// producer                       // consumer
sem_wait(empty);                  sem_wait(full);
sem_wait(mutex);                  sem_wait(mutex);
buf[in] = item;                   item = buf[out];
in = (in + 1) % SLOTS;            out = (out + 1) % SLOTS;
sem_post(mutex);                  sem_post(mutex);
sem_post(full);                   sem_post(empty);
```

The producer creates and initializes the shared memory and semaphores. Consumers only open the existing ones.

## Files

| File | Purpose |
|---|---|
| `ring.h` | Shared layout (`ring_t`, `item_t`), object names, `SLOTS` |
| `shm_setup.c/.h` | Create/open, map, unmap and unlink the shared memory |
| `sem_setup.c/.h` | Create/open, close and unlink the three semaphores |
| `producer.c` | Writes `N` items `{seq, payload}` into the ring |
| `consumer.c` | Reads `N` items and prints `seq pid` for each |
| `run_test.sh` | Concurrency test: 1 producer, 3 consumers |
| `Makefile` | Builds both programs; `make clean` also removes leftover IPC objects |

## Build

Requires Linux (or WSL) with `gcc` and `make`.

```bash
make            # builds ./producer and ./consumer
make clean      # removes binaries and /dev/shm/myring, /dev/shm/sem.myring_*
```

## Run

Simple run in two terminals (default 20 items each):

```bash
./producer 20     # terminal 1: creates the ring and produces items
./consumer 20     # terminal 2: consumes them
```

Concurrency test:

```bash
./run_test.sh
```

It produces 3000 items, runs 3 consumers of 1000 items each at the same time, then checks the result:

```
=== producer (3000) + 3 consumers (1000 each), concurrent ===
consumed total:  3000
consumed unique: 3000
no duplicates:   PASS
no missing:      PASS
```

## Notes

- Run `make clean` (or `run_test.sh`, which cleans first) between manual runs. The programs don't unlink the IPC objects, and a reopened semaphore keeps its old count.
- `run_test.sh` gives the producer 0.3 s to create the objects before starting consumers. On a very slow machine a consumer may start too early and fail with `shm_open: No such file or directory`.
