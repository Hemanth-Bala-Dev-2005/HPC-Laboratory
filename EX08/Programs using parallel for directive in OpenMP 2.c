#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    int n;
    printf("Enter the number of result:");
    if (scanf("%d", &n) != 1) return 1;

    double constant = 5.5;
    FILE *fp;

    double *arr = (double*)malloc(n * sizeof(double));
    int i;
    for (i = 0; i < n; i++) {
        arr[i] = i * 2;
    }

    omp_set_num_threads(10);

    // Capture the start time for the entire parallel section
    double total_start = omp_get_wtime();

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        double start_time = omp_get_wtime();

        #pragma omp for
        for (i = 0; i < n; i++) {
            arr[i] += constant;
        }

        double end_time = omp_get_wtime();
        printf("thread %d time taken: %f seconds\n", tid, end_time - start_time);
    }

    // Capture the end time for the entire parallel section
    double total_end = omp_get_wtime();

    fp = fopen("result1.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        free(arr);
        return 1;
    }

    for (i = 0; i < n; i++) {
        fprintf(fp, "Index %d: %.1f\n", i, arr[i]);
    }
    fclose(fp);

    printf("\n--- Timing Results ---\n");
    printf("Total parallel execution time: %f seconds\n\n", total_end - total_start);

    printf("First 10 results:\n");
    int limit = (n < 10) ? n : 10;
    for (i = 0; i < limit; i++) {
        printf("Result[%d]: %.1f\n", i, arr[i]);
    }

    printf("\nAll results have been saved to 'result1.txt'.\n");

    free(arr);
    return 0;
}