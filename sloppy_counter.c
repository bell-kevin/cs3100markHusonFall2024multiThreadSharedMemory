#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define NUM_THREADS 5

long global_counter = 0;
pthread_mutex_t global_lock;
long threshold;
long local_count_target;

typedef struct {
    long local_counter;
    int thread_id;
} thread_data;

void *sloppy_count(void *arg) {
    thread_data *data = (thread_data *) arg;
    long local_sum = 0;

    for (long i = 0; i < local_count_target; i++) {
        data->local_counter++;
        if (data->local_counter >= threshold) {
            pthread_mutex_lock(&global_lock);
            global_counter += data->local_counter;
            pthread_mutex_unlock(&global_lock);
            data->local_counter = 0;
        }
    }

    // Add any remaining count in the local counter
    pthread_mutex_lock(&global_lock);
    global_counter += data->local_counter;
    pthread_mutex_unlock(&global_lock);

    pthread_exit(NULL);
}

long calculate_time(struct timeval start, struct timeval end) {
    return ((end.tv_sec - start.tv_sec) * 1000000L + end.tv_usec) - start.tv_usec;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <count_per_thread> <threshold>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    local_count_target = atol(argv[1]);
    threshold = atol(argv[2]);

    pthread_t threads[NUM_THREADS];
    thread_data thread_args[NUM_THREADS];

    pthread_mutex_init(&global_lock, NULL);

    struct timeval start, end;
    gettimeofday(&start, NULL);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args[i].local_counter = 0;
        thread_args[i].thread_id = i;
        pthread_create(&threads[i], NULL, sloppy_count, (void *)&thread_args[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    gettimeofday(&end, NULL);
    long elapsed_time = calculate_time(start, end);

    printf("Threshold: %ld, Time elapsed: %ld microseconds, Final Global Counter: %ld\n", threshold, elapsed_time, global_counter);

    pthread_mutex_destroy(&global_lock);
    pthread_exit(NULL);
}
