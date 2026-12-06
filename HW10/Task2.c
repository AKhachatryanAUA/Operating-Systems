#define _POSIX_C_SOURCE 200809L
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_PAIRS 4
#define OPERATIONS 10000

long long balance = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

int use_spin = 0;
int is_long_cs = 0;

void lock_account(void) {
    if (use_spin) pthread_spin_lock(&spinlock);
    else pthread_mutex_lock(&mutex);
}

void unlock_account(void) {
    if (use_spin) pthread_spin_unlock(&spinlock);
    else pthread_mutex_unlock(&mutex);
}

void* deposit(void* arg) {
    (void)arg;
    for (int i = 0; i < OPERATIONS; i++) {
        lock_account();
        balance++;
        if (is_long_cs) usleep(100);
        unlock_account();
    }
    return NULL;
}

void* withdraw(void* arg) {
    (void)arg;
    for (int i = 0; i < OPERATIONS; i++) {
        lock_account();
        balance--;
        if (is_long_cs) usleep(100);
        unlock_account();
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <mutex|spin> <short|long>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "spin") == 0) use_spin = 1;
    else if (strcmp(argv[1], "mutex") != 0) {
        fprintf(stderr, "First arg must be 'mutex' or 'spin'\n");
        return 1;
    }

    if (strcmp(argv[2], "long") == 0) is_long_cs = 1;
    else if (strcmp(argv[2], "short") != 0) {
        fprintf(stderr, "Second arg must be 'short' or 'long'\n");
        return 1;
    }

    pthread_mutex_init(&mutex, NULL);
    pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    pthread_t dep_threads[NUM_PAIRS];
    pthread_t wit_threads[NUM_PAIRS];

    for (int i = 0; i < NUM_PAIRS; i++) {
        pthread_create(&dep_threads[i], NULL, deposit, NULL);
        pthread_create(&wit_threads[i], NULL, withdraw, NULL);
    }

    for (int i = 0; i < NUM_PAIRS; i++) {
        pthread_join(dep_threads[i], NULL);
        pthread_join(wit_threads[i], NULL);
    }

    printf("Mode: %s + %s CS | Final balance: %lld\n", argv[1], argv[2], balance);

    pthread_mutex_destroy(&mutex);
    pthread_spin_destroy(&spinlock);
    return 0;
}