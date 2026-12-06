#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#ifdef __APPLE__
#include <dispatch/dispatch.h>
typedef dispatch_semaphore_t sem_t;
static inline int sem_init(sem_t *s, int p, unsigned int v) { (void)p; *s = dispatch_semaphore_create((long)v); return *s ? 0 : -1; }
static inline int sem_wait(sem_t *s) { return (int)dispatch_semaphore_wait(*s, DISPATCH_TIME_FOREVER); }
static inline int sem_post(sem_t *s) { dispatch_semaphore_signal(*s); return 0; }
static inline int sem_destroy(sem_t *s) { (void)s; return 0; }
#else
#include <semaphore.h>
#endif

#define N 10

sem_t semA, semB, semC;

void* thread_A(void* arg) {
    (void)arg;
    for (int i = 0; i < N; i++) {
        sem_wait(&semA);
        printf("A %d ", i);
        fflush(stdout);
        sem_post(&semB);
    }
    return NULL;
}

void* thread_B(void* arg) {
    (void)arg;
    for (int i = 0; i < N; i++) {
        sem_wait(&semB);
        printf("B %d ", i);
        fflush(stdout);
        sem_post(&semC);
    }
    return NULL;
}

void* thread_C(void* arg) {
    (void)arg;
    for (int i = 0; i < N; i++) {
        sem_wait(&semC);
        printf("C %d\n", i);
        sem_post(&semA);
    }
    return NULL;
}

int main(void) {
    sem_init(&semA, 0, 1);
    sem_init(&semB, 0, 0);
    sem_init(&semC, 0, 0);

    pthread_t tA, tB, tC;
    pthread_create(&tA, NULL, thread_A, NULL);
    pthread_create(&tB, NULL, thread_B, NULL);
    pthread_create(&tC, NULL, thread_C, NULL);

    pthread_join(tA, NULL);
    pthread_join(tB, NULL);
    pthread_join(tC, NULL);

    sem_destroy(&semA);
    sem_destroy(&semB);
    sem_destroy(&semC);
    return 0;
}