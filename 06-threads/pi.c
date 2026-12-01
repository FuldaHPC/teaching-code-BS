/* Praktikum 6, Aufgabe 3 - Calculate Pi using nummerical integration
 *
 * Compile: gcc -o pi pi.c
 * Execute: ./pi <n>
 *
 * Sven Reißmann (sven.reissmann@rz.hs-fulda.de)
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* This function returns a point in time
 */
double now () {
    struct timespec ts;
    clock_gettime (CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

/* The function we use: f(x) = 4 / (1 + x²)
 */
static inline double f (double x) {
    return 4.0 / (1.0 + x * x);
}

int main (int argc, char** argv) {
    /* We need exactly one parameter -> argc = 2
     */
    if (argc != 2) {
        fprintf (stderr, "Usage: %s <n>\n", argv[0]);
        exit (EXIT_FAILURE);
    }

    /* Get the parameter for n, and calculate h=1/n
     * (which is the width of each rectangle)
     *
     */
    long long n = atoll (argv[1]);
    double h = 1.0 / n;

    /* Start time measurement
     */
    double start = now ();

    /* Calculate the function value for the middle of each rectangle,
     * multiply by the width of the rectangle, and sum them all up.
     */
    double pi = 0.0;
    for (long long i = 0; i < n; i++) {
        double x = (i + 0.5) * h;
        pi += f(x) * h;
    }
 
    /* Stop time measurement
     */
    double end = now ();

    /* Output the results
     */
    printf("pi ≈ %.15f\n", pi);
    printf("time: %.5f s\n", end - start);

    exit (EXIT_SUCCESS);
}
