#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>
#include <stdlib.h>

float time_diff(struct timespec s, struct timespec e) {
    return (e.tv_sec - s.tv_sec) * 1000.0 + (e.tv_nsec - s.tv_nsec) / 1000.0;
}

int main() {
    int r, c, i;
    printf("Enter rows and columns: ");
    scanf("%d %d", &r, &c);

    int *A   = (int*) malloc(r * c * sizeof(int));
    int *B   = (int*) malloc(r * c * sizeof(int));
    int *Res = (int*) malloc(r * c * sizeof(int)); // Reusable result buffer

    if (!A || !B || !Res) {
        printf("Memory allocation failed\n");
        return 1;
    }

    srand(time(NULL));
    for (i = 0; i < r * c; i++) {
        A[i] = rand() % 10;
        B[i] = rand() % 10;
    }

    int fd[2];
    pipe(fd);

    pid_t pid1 = fork();
    if (pid1 == 0) {   // CHILD 1: Addition Task
        close(fd[0]);
        struct timespec cs, ce;
        clock_gettime(CLOCK_MONOTONIC, &cs);

        for (i = 0; i < r * c; i++) Res[i] = A[i] + B[i];

        clock_gettime(CLOCK_MONOTONIC, &ce);
        double c1_time = time_diff(cs, ce);
        write(fd[1], &c1_time, sizeof(c1_time));
        printf("Child 1 (Addition) Execution Time: %f ms\n", c1_time);
        close(fd[1]);
        exit(0);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {   // CHILD 2: Subtraction Task
        close(fd[0]);
        struct timespec cs2, ce2;
        clock_gettime(CLOCK_MONOTONIC, &cs2);

        for (i = 0; i < r * c; i++) Res[i] = A[i] - B[i];

        clock_gettime(CLOCK_MONOTONIC, &ce2);
        double c2_time = time_diff(cs2, ce2);
        write(fd[1], &c2_time, sizeof(c2_time));
        printf("Child 2 (Subtraction) Execution Time: %f ms\n", c2_time);
        close(fd[1]);
        exit(0);
    }

    // PARENT: Management only
    close(fd[1]);

    double c1_time, c2_time;
    // Read times from the pipe
    read(fd[0], &c1_time, sizeof(c1_time));
    read(fd[0], &c2_time, sizeof(c2_time));

    wait(NULL); // Wait for Child 1
    wait(NULL); // Wait for Child 2

    // Calculate Parallel Time (The time the longest process took)
    double max_time = (c1_time > c2_time) ? c1_time : c2_time;

    printf("\nTotal Parallel Execution Time (MAX): %f ms\n", max_time);

    close(fd[0]);
    free(A); free(B); free(Res);
    return 0;
}