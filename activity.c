#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 10000
int arr[SIZE];
long long partial_sum[10];  // To store partial sums from threads

// Function for each thread to calculate partial sum
void* sum_part(void* arg) {
    int thread_part = *(int*)arg;
    int threads = thread_part >> 16;  // upper bits = total threads
    int part = thread_part & 0xFFFF;  // lower bits = thread index

    int start = part * (SIZE / threads);
    int end = (part == threads - 1) ? SIZE : start + (SIZE / threads);

    long long sum = 0;
    for (int i = start; i < end; i++)
        sum += arr[i];

    partial_sum[part] = sum;
    return NULL;
}

// Function to get current time in seconds
double get_time() {
    struct timespec t;
    clock_gettime(CLOCK_REALTIME, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

int main() {
    srand(time(0));

    // ---- Step 1: Initialize array with random numbers ----
    for (int i = 0; i < SIZE; i++)
        arr[i] = rand() % 100 + 1;

    // ---- Step 2: Serial sum ----
    double start = get_time();
    long long serial_sum = 0;
    for (int i = 0; i < SIZE; i++)
        serial_sum += arr[i];
    double end = get_time();
    double serial_time = end - start;
    printf("Serial Sum: %lld, Time: %.6f seconds\n", serial_sum, serial_time);

    // ---- Step 3: Parallel sum with 4, 5, 10 threads ----
    int thread_counts[] = {4, 5, 10};
    for (int t = 0; t < 3; t++) {
        int num_threads = thread_counts[t];
        pthread_t threads[num_threads];
        int args[num_threads];

        start = get_time();
        for (int i = 0; i < num_threads; i++) {
            args[i] = (num_threads << 16) | i;
            pthread_create(&threads[i], NULL, sum_part, &args[i]);
        }

        for (int i = 0; i < num_threads; i++)
            pthread_join(threads[i], NULL);

        long long total = 0;
        for (int i = 0; i < num_threads; i++)
            total += partial_sum[i];
        end = get_time();

        double parallel_time = end - start;
        double speedup = serial_time / parallel_time;

        printf("\nThreads: %d\n", num_threads);
        printf("Parallel Sum: %lld, Time: %.6f seconds\n", total, parallel_time);
        printf("Speedup: %.2fx\n", speedup);
    }

    return 0;
}
