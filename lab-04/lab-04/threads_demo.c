#include <pthread.h>
#include <stdio.h>

#define NUM_THREADS 4
#define ITERATIONS 10

typedef struct {
    long index;
    long result;
} Job;

static void *worker(void *arg) {
    Job *job = (Job *)arg;
    job->result = 0;

    for (long i = 1; i <= ITERATIONS; i++) {
        job->result += i + job->index * 1000;
    }

    printf("Потік %ld: часткова сума = %ld\n", job->index, job->result);
    return NULL;
}

int main(void) {
    pthread_t threads[NUM_THREADS];
    Job jobs[NUM_THREADS];

    for (long i = 0; i < NUM_THREADS; i++) {
        jobs[i].index = i;
        jobs[i].result = 0;
        int error = pthread_create(&threads[i], NULL, worker, &jobs[i]);
        if (error != 0) {
            fprintf(stderr, "pthread_create failed: %d\n", error);
            return 1;
        }
    }

    long total = 0;
    for (long i = 0; i < NUM_THREADS; i++) {
        int error = pthread_join(threads[i], NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_join failed: %d\n", error);
            return 1;
        }
        total += jobs[i].result;
    }

    printf("Загальна сума: %ld\n", total);
    return 0;
}
