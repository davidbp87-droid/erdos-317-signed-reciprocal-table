#!/bin/bash
for n in $(seq 1 34); do
  echo "=== n=$n $(date -u +%H:%M:%S)"
  nice -n 10 ./mitm317 $n
done
echo TABLE_DONE
