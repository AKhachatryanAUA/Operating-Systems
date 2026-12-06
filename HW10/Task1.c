#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 4
#define INCREMENTS 1000000LL

long long counter = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

typedef enum { MODE_NONE, MODE_MUTEX, MODE_SPIN } run_mode_t;
run_mode_t current_mode = MODE_NONE;

void* worker(void* arg) {
    (void)arg;
    for (long long i = 0; i < INCREMENTS; i++) {
        if (current_mode == MODE_NONE) {
            counter++;
        } else if (current_mode == MODE_MUTEX) {
            pthread_mutex_lock(&mutex);
            counter++;
            pthread_mutex_unlock(&mutex);
        } else if (current_mode == MODE_SPIN) {
            pthread_spin_lock(&spinlock);
            counter++;
            pthread_spin_unlock(&spinlock);
        }
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <none|mutex|spin>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "none") == 0) current_mode = MODE_NONE;
    else if (strcmp(argv[1], "mutex") == 0) current_mode = MODE_MUTEX;
    else if (strcmp(argv[1], "spin") == 0) current_mode = MODE_SPIN;
    else {
        fprintf(stderr, "Invalid mode. Choose: none, mutex, spin\n");
        return 1;
    }

    pthread_mutex_init(&mutex, NULL);
    pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, worker, NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Mode: %s\n", argv[1]);
    printf("Expected value: %lld\n", NUM_THREADS * INCREMENTS);
    printf("Actual value:   %lld\n", counter);

    pthread_mutex_destroy(&mutex);
    pthread_spin_destroy(&spinlock);
    return 0;
}