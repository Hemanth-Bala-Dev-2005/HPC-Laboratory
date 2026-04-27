#include <stdio.h>
#include <omp.h>

double f(double x)
{
    return x * x;
}

int main()
{
    int i, n, n_threads;
    printf("\nEnter the number of trapezoids: ");
    scanf("%d", &n);

    double a, b;
    printf("Enter a and b: ");
    scanf("%lf %lf", &a, &b);

    printf("Enter the number of threads: ");
    scanf("%d", &n_threads);

    double h, integral = 0.0;
    h = (b - a) / n;

    // Arrays to track data per thread
    double thread_sum[n_threads];
    double thread_min[n_threads];
    double thread_max[n_threads];

    // Initialize tracking arrays
    for (i = 0; i < n_threads; i++)
    {
        thread_sum[i] = 0.0;
        thread_min[i] = 1e9;
        thread_max[i] = -1e9;
    }

    omp_set_num_threads(n_threads);

    printf("\n--- Execution Details ---\n");
    #pragma omp parallel for reduction(+:integral)
    for (i = 0; i < n; i++)
    {
        int tid = omp_get_thread_num();
        double x_i = a + i * h;
        double x_next = a + (i + 1) * h;
        double local_area = (h / 2.0) * (f(x_i) + f(x_next));

        integral += local_area;
        thread_sum[tid] += local_area; // Accumulate the sum for this specific thread

        // Printing individual area AND the current local sum for the thread
        printf("Thread %d -> Trapezoid %d: Area = %f | Local Sum = %f\n", tid, i, local_area, thread_sum[tid]);

        if (x_i < thread_min[tid])
            thread_min[tid] = x_i;
        if (x_next > thread_max[tid])
            thread_max[tid] = x_next;
    }

    printf("\n--- Per Thread Summary ---\n");
    for (i = 0; i < n_threads; i++)
    {
        if (thread_min[i] <= thread_max[i])
        {
            printf("Thread %d: Final Local Sum = %f, Range = [%f to %f]\n",
                    i, thread_sum[i], thread_min[i], thread_max[i]);
        }
    }

    printf("\nApproximate integral = %f\n", integral);

    return 0;
}
