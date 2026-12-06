#define _POSIX_C_SOURCE 200809L
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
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

#define K 3
#define NUM_JOBS 10

sem_t printers;
pthread_mutex_t count_mutex;
int active_printers = 0;

void* print_job(void* arg) {
    int id = *(int*)arg;

    sem_wait(&printers);

    pthread_mutex_lock(&count_mutex);
    active_printers++;
    printf("Thread %2d is printing... [Active printers: %d/%d]\n", id, active_printers, K);
    pthread_mutex_unlock(&count_mutex);

    usleep(200000);

    pthread_mutex_lock(&count_mutex);
    active_printers--;
    printf("Thread %2d finished.      [Active printers: %d/%d]\n", id, active_printers, K);
    pthread_mutex_unlock(&count_mutex);

    sem_post(&printers);
    return NULL;
}

int main(void) {
    sem_init(&printers, 0, K);
    pthread_mutex_init(&count_mutex, NULL);

    pthread_t threads[NUM_JOBS];
    int job_ids[NUM_JOBS];

    for (int i = 0; i < NUM_JOBS; i++) {
        job_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, print_job, &job_ids[i]);
    }

    for (int i = 0; i < NUM_JOBS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&printers);
    pthread_mutex_destroy(&count_mutex);
    return 0;
}