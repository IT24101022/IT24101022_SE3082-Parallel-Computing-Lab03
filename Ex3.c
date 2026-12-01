#include <stdio.h>
#include <math.h>
#include <omp.h>

int main() {
    long long N = 10000000;
    double S = 0.0;

    double tstart = omp_get_wtime();

    #pragma omp parallel for reduction(+:S)
    for (long long i = 1; i <= N; i++) {
        double x = (double)i;
        S += (i - (double)i * i + sqrt(2 * x * (i + 1)));
    }

    double tstop = omp_get_wtime();

    printf("S = %f\n", S);
    printf("Time taken: %f seconds\n", tstop - tstart);

    return 0;
}