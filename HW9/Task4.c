#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* calculate_square(void* arg) {
    int num = *(int*)arg;
    int square = num * num;
    printf("Square of %d is %d\n", num, square);
    return NULL;
}

int main() {
    int numbers[] = {1, 2, 3, 4, 5};
    int n = sizeof(numbers) / sizeof(numbers[0]);
    pthread_t threads[n];

    for (int i = 0; i < n; i++) {
        if (pthread_create(&threads[i], NULL, calculate_square, &numbers[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    for (int i = 0; i < n; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}