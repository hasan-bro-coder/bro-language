#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000 // number of iterations
#define SIZE 100  // size of array

int main()
{
    clock_t start, end;
    double stack_time, heap_time;

    // --- Stack allocation test ---
    start = clock();
    for (int i = 0; i < N; i++)
    {
        int arr[SIZE]; // allocate on stack
        arr[0] = i;    // use it (to avoid optimization)
    }
    end = clock();
    stack_time = (double)(end - start) / CLOCKS_PER_SEC;

    // --- Heap allocation test ---
    start = clock();
    for (int i = 0; i < N; i++)
    {
        int *arr = (int *)malloc(SIZE * sizeof(int)); // allocate on heap
        arr[0] = i;                                   // use it
        free(arr);                                    // free memory
    }
    end = clock();
    heap_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Stack allocation time: %f seconds\n", stack_time);
    printf("Heap allocation time : %f seconds\n", heap_time);
    printf("faster: %f%%", (heap_time / stack_time) * 100);

    return 0;
}