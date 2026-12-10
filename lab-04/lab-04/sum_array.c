#include <pthread.h>
#include <stdio.h>

#define ARR_SIZE 100
#define NUM_THREADS 4

typedef struct {
    int start;
    int end;
    long sum;
} Slice;

static int data[ARR_SIZE];

static void *sum_slice(void *arg) {
    Slice *slice = (Slice *)arg;
    slice->sum = 0;

    for (int i = slice->start; i < slice->end; i++) {
        slice->sum += data[i];
    }

    return NULL;
}

int main(void) {
    for (int i = 0; i < ARR_SIZE; i++) {
        data[i] = i + 1;
    }

    pthread_t threads[NUM_THREADS];
    Slice slices[NUM_THREADS];
    int per = ARR_SIZE / NUM_THREADS;

    for (int t = 0; t < NUM_THREADS; t++) {
        slices[t].start = t * per;
        slices[t].end = (t + 1) * per;
        slices[t].sum = 0;

        int error = pthread_create(&threads[t], NULL, sum_slice, &slices[t]);
        if (error != 0) {
            fprintf(stderr, "pthread_create failed: %d\n", error);
            return 1;
        }
    }

    long total = 0;
    for (int t = 0; t < NUM_THREADS; t++) {
        int error = pthread_join(threads[t], NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_join failed: %d\n", error);
            return 1;
        }
        total += slices[t].sum;
    }

    printf("Сума 1..%d = %ld\n", ARR_SIZE, total);
    return 0;
}
