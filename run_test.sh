#!/bin/bash
# Runs producer (3000 items) + 3 concurrent consumers (1000 each),
# then verifies no item was lost or consumed twice.

set -e
TOTAL=3000
PERCONS=1000

# Clean any leftover objects from a previous run.
rm -f /dev/shm/myring /dev/shm/sem.myring_* 2>/dev/null || true

echo "=== producer ($TOTAL) + 3 consumers ($PERCONS each), concurrent ==="

./producer $TOTAL > /tmp/prod.log 2>&1 &
PROD=$!
sleep 0.3                         # let producer create shm+sems first

./consumer $PERCONS > /tmp/c1.log 2>&1 &
./consumer $PERCONS > /tmp/c2.log 2>&1 &
./consumer $PERCONS > /tmp/c3.log 2>&1 &

wait                              # wait for all background jobs

# Aggregate consumed seq numbers.
cat /tmp/c1.log /tmp/c2.log /tmp/c3.log | awk '{print $1}' | sort -n > /tmp/all.txt

echo "consumed total:  $(wc -l < /tmp/all.txt)"
echo "consumed unique: $(sort -nu /tmp/all.txt | wc -l)"

# Duplicate check
if [ -z "$(sort -n /tmp/all.txt | uniq -d)" ]; then
    echo "no duplicates:   PASS"
else
    echo "no duplicates:   FAIL"; fi

# Missing check
seq 0 $((TOTAL-1)) | sort -n > /tmp/exp.txt
sort -nu /tmp/all.txt > /tmp/uniq.txt
if [ -z "$(comm -23 /tmp/exp.txt /tmp/uniq.txt)" ]; then
    echo "no missing:      PASS"
else
    echo "no missing:      FAIL"; fi
