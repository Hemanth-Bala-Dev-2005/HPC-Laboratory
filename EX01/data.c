#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <time.h>
int main() {
    int r1, c1, r2, c2, i, j, k;
    struct timespec start, end;

    srand(time(NULL)); // Seed for random values

    printf("Enter size of matrix A (rows cols): ");
    scanf("%d %d", &r1, &c1);
    printf("Enter size of matrix B (rows cols): ");
    scanf("%d %d", &r2, &c2);

    if (c1 != r2) {
        fprintf(stderr, "Matrix multiplication not possible!\n");
return 1;
    }

    // 1. Dynamic Allocation for input matrices A and B
    int *A = (int *)malloc(r1 * c1 * sizeof(int));
    int *B = (int *)malloc(r2 * c2 * sizeof(int));

    // 2. Randomly generate matrix elements
    for (i = 0; i < r1 * c1; i++) A[i] = rand() % 10;
    for (i = 0; i < r2 * c2; i++) B[i] = rand() % 10;
    size_t size_C = r1 * c2 * sizeof(int);
    size_t size_Times = r1 * sizeof(double); // Store time taken by each row/child

    int shmid_C = shmget(IPC_PRIVATE, size_C, IPC_CREAT | 0666);
    int shmid_T = shmget(IPC_PRIVATE, size_Times, IPC_CREAT | 0666);

    int *c = (int *)shmat(shmid_C, NULL, 0);
    double *times = (double *)shmat(shmid_T, NULL, 0);

    for (i = 0; i < r1; i++) {
        pid_t pid = fork();
        if (pid == 0) { // Child Process
            clock_gettime(CLOCK_MONOTONIC, &start); // Start high-res timer
            for (j = 0; j < c2; j++) {
                int sum = 0;
                for (k = 0; k < c1; k++) {
                    sum += A[i * c1 + k] * B[k * c2 + j];
                }
                c[i * c2 + j] = sum;
            }

            clock_gettime(CLOCK_MONOTONIC, &end); // End timer
            double time_taken = (end.tv_sec - start.tv_sec)*1000+
                                (end.tv_nsec - start.tv_nsec) / 1000;
 times[i] = time_taken; // Store time in shared memory

            shmdt(c);
            shmdt(times);
            exit(0);
        }
    }

    // Parent waits for all children
    for (i = 0; i < r1; i++) wait(NULL);

    // 4. Find Maximum Execution Time
    double max_time = 0;
    for (i = 0; i < r1; i++) {
        if (times[i] > max_time) max_time = times[i];
    }

    printf("\nMaximum Child Execution Time: %2f ms\n", max_time);
    // Cleanup
    free(A);
    free(B);
    shmdt(c);
    shmdt(times);
    shmctl(shmid_C, IPC_RMID, NULL);
    shmctl(shmid_T, IPC_RMID, NULL);
return 0;
}