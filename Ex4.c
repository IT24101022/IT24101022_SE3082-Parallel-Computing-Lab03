#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    long long N = 10000000;
    long long circle_points = 0;

    double tstart = omp_get_wtime();

    #pragma omp parallel
    {
        unsigned int seed = omp_get_thread_num() + 1;
        long long local_count = 0;

        #pragma omp for
        for (long long i = 0; i < N; i++) {
            double x = (double)rand_r(&seed) / RAND_MAX;
            double y = (double)rand_r(&seed) / RAND_MAX;

            if (x * x + y * y <= 1.0) {
                local_count++;
            }
        }

        #pragma omp atomic
        circle_points += local_count;
    }

    double pi = 4.0 * circle_points / N;
    double tstop = omp_get_wtime();

    printf("Pi = %f\n", pi);
    printf("Time taken: %f seconds\n", tstop - tstart);

    return 0;
}