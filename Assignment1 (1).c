#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    clock_t start, end; 
    long double cpu_time;
    long size;

    // Ask user for input size
    printf("Enter the array size: ");
    scanf("%ld", &size);

    float *arr = (float*) malloc(size * sizeof(float));
    if(arr == NULL) {
        printf("Memory allocation failed for size %ld\n", size);
        return 1;
    }

    start = clock();

    // Initialize array with random floats
    for(long i = 0; i < size; i++) {
        arr[i] = (float)rand() / RAND_MAX;
    }

    end = clock();
    cpu_time = (long double)(end - start) / CLOCKS_PER_SEC;

    printf("Input Size: %ld\n", size);
    printf("Execution Time: %Lf seconds\n", cpu_time);

    free(arr);
    return 0;
}
