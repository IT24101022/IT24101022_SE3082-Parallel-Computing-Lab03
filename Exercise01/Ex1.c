#include <stdio.h>
#include <time.h>

int main() {
    long long N = 1000000000LL;
    double sum = 0.0;

    clock_t start = clock();

    for (long long i = 1; i <= N; i++) {
        double x = (i - 0.5) / N;
        sum += 1.0 / (1.0 + x * x);
    }

    double pi = (4.0 / N) * sum;

    clock_t end = clock();

    printf("Pi = %.10lf\n", pi);
    printf("Time taken %lf seconds\n", ((double)(end - start)) / CLOCKS_PER_SEC);

    return 0;
}