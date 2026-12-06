#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

void* print_numbers(void* arg) {
    int thread_num = *(int*)arg;
    pthread_t tid = pthread_self();
    for (int i = 1; i <= 5; i++) {
        printf("Thread %d (ID: %lu): %d\n", thread_num, (unsigned long)tid, i);
        usleep(10000); // Small delay to encourage interleaving
    }
    return NULL;
}

int main() {
    pthread_t threads[3];
    int thread_args[3];

    for (int i = 0; i < 3; i++) {
        thread_args[i] = i + 1;
        if (pthread_create(&threads[i], NULL, print_numbers, &thread_args[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}