#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

#define TOTAL_SAMPLES 10000000LL

int main() {
    long long circle_points = 0;
    long long square_points = TOTAL_SAMPLES;
    double pi;

    double tstart, tstop, tcalc;

    // Set number of threads explicitly (e.g., 4 threads)
    int num_threads = 4;
    omp_set_num_threads(num_threads);
    printf("Running Monte Carlo Pi Estimation with %d threads...\n", num_threads);

    // -------------------------------------------------------------
    // Start timing the parallel calculation
    // -------------------------------------------------------------
    tstart = omp_get_wtime();

    #pragma omp parallel
    {
        // Thread-safe seed generation for rand_r()
        unsigned int seed = (unsigned int)time(NULL) ^ omp_get_thread_num();

        #pragma omp for reduction(+:circle_points)
        for (long long i = 0; i < TOTAL_SAMPLES; i++) {
            // Randomly generated x and y values in range [0, 1]
            double rand_x = (double)rand_r(&seed) / RAND_MAX;
            double rand_y = (double)rand_r(&seed) / RAND_MAX;

            // Distance from origin squared: x^2 + y^2
            double origin_dist = rand_x * rand_x + rand_y * rand_y;

            // Checking if (x, y) lies inside the unit circle (R = 1)
            if (origin_dist <= 1.0) {
                circle_points++;
            }
        }
    }

    tstop = omp_get_wtime();

    // Calculate time in milliseconds (1 second = 1000 ms)
    tcalc = (tstop - tstart) * 1000.0;

    // Calculate final estimated Pi value
    pi = (4.0 * circle_points) / square_points;

    // Output Results
    printf("\nTotal Samples             : %lld\n", square_points);
    printf("Points Inside Circle      : %lld\n", circle_points);
    printf("Final Estimation of Pi    : %.6f\n", pi);
    printf("Calculation Time (tcalc)  : %.3f ms\n", tcalc);

    return 0;
}
