#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int* array;
    int start;
    int end;
    int thread_id;
} ThreadData;

void* partial_sum(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int sum = 0;
    for (int i = data->start; i < data->end; i++) {
        sum += data->array[i];
    }
    printf("Thread %d: Sum of elements from index %d to %d is %d\n",
           data->thread_id, data->start, data->end - 1, sum);
    return NULL;
}

int main() {
    int arr[] = {10, 20, 30, 40, 50, 60, 70, 80};
    int n = sizeof(arr) / sizeof(arr[0]);
    int mid = n / 2;

    pthread_t threads[2];
    ThreadData data[2];

    data[0] = (ThreadData){arr, 0, mid, 1};
    data[1] = (ThreadData){arr, mid, n, 2};

    for (int i = 0; i < 2; i++) {
        if (pthread_create(&threads[i], NULL, partial_sum, &data[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    for (int i = 0; i < 2; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}