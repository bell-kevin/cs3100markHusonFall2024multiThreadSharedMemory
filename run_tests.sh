#!/bin/bash

COUNT_PER_THREAD=1000000000  # Or a smaller count if testing with 5 billion is too long
THRESHOLDS=(1 2 5 10 20 30 40 50 60 70 80 90 100)
REPEATS=5

echo "Running tests on single CPU configuration..."
for threshold in "${THRESHOLDS[@]}"; do
    total_time=0
    for ((i = 1; i <= REPEATS; i++)); do
        result=$(./sloppy_counter $COUNT_PER_THREAD $threshold)
        echo "$result"
        # Extract only the numeric part of the time using grep
        time=$(echo "$result" | grep -oP '\d+(?= microseconds)')
        total_time=$((total_time + time))
    done
    avg_time=$((total_time / REPEATS))
    echo "Threshold: $threshold, Average Time: $avg_time microseconds"
done

echo "Running tests on multiple CPU configuration..."
# To switch to multi-CPU configuration, you can set up CPU affinity or run on a system with multiple cores.
for threshold in "${THRESHOLDS[@]}"; do
    total_time=0
    for ((i = 1; i <= REPEATS; i++)); do
        result=$(./sloppy_counter $COUNT_PER_THREAD $threshold)
        echo "$result"
        time=$(echo "$result" | grep -oP '\d+(?= microseconds)')
        total_time=$((total_time + time))
    done
    avg_time=$((total_time / REPEATS))
    echo "Threshold: $threshold, Average Time: $avg_time microseconds"
done
