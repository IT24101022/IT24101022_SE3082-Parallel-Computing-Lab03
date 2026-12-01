#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    long long N = 1000000000LL;
    double sum = 0.0;

    int num_threads = 4;
    omp_set_num_threads(num_threads);
    printf("Running with %d threads.\n", num_threads);

    // Array to hold each thread's partial sum safely without atomic/reduction
    double partial_sums[num_threads];
    for (int t = 0; t < num_threads; t++) {
        partial_sums[t] = 0.0;
    }

    double start_time = omp_get_wtime();

    // STRICTLY using #pragma omp parallel for
    #pragma omp parallel for
    for (long long i = 1; i <= N; i++) {
        int tid = omp_get_thread_num(); // Get current thread index (0 to num_threads - 1)
        double x = (i - 0.5) / N;
        partial_sums[tid] += 1.0 / (1.0 + x * x);
    }

    // Master thread adds up all partial sums
    for (int t = 0; t < num_threads; t++) {
        sum += partial_sums[t];
    }

    double pi = (4.0 / N) * sum;

    double end_time = omp_get_wtime();

    printf("Pi = %.10lf\n", pi);
    printf("Time taken: %f seconds\n", end_time - start_time);

    return 0;
}
