#include <omp.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include <stdbool.h>

#include "sorting.h"

/*
   odd-even sort -- sequential, parallel --
*/

void sequential_oddeven_sort(uint64_t *T, const uint64_t size) {
    /* TODO: sequential implementation of odd-even sort */
    if (size < 2) {
        return;
    };

    // print the array
    // printf("Initial array: ");
    // print_array(T, size);

    bool sorted = false;

    // Parallel bubble sort: swap adjacent elements in ascending order until the array is sorted
    // Each iteration of the while loop consists of two phases: an even phase and an odd phase.
    while (!sorted) {
        int sorted_even = 1; 
        int sorted_odd = 1;

        // Even phase: swap elements from index 0
        for (int i = 0; i < size - 1; i += 2) {
            if (T[i] > T[i + 1]) {
                uint64_t tmp = T[i];
                T[i] = T[i + 1];
                T[i + 1] = tmp;
                sorted_even = 0;
            }
        }
        
        // printf("Sorted array(even): ");
        // print_array(T, size);

        // Odd phase: swap elements from index 1
        for (int i = 1; i < size; i += 2) {
            int next_index = (i + 1) % size; 

            // In case of the last and the first element comparison, swap logic is different because the bigger value should stay at the end of the array.
            if (next_index == 0) {
                if (T[size - 1] < T[0]) { 
                    uint64_t tmp2 = T[size - 1];
                    T[size - 1] = T[0];
                    T[0] = tmp2;
                    sorted_odd = 0;
                }
            } 
            // Regular swap logic for odd phase
            else {
                if (T[i] > T[next_index]) {
                    uint64_t tmp = T[i];
                    T[i] = T[next_index];
                    T[next_index] = tmp;
                    sorted_odd = 0; 
                }
            }
        }

        // printf("Sorted array(odd): ");
        // print_array(T, size);

        // if both even and odd phases made no swaps, the array is sorted
        if (sorted_even && sorted_odd) {
            sorted = true;
        }
    }

    return;
}

void parallel_oddeven_sort(uint64_t *T, const uint64_t size) {

    /* TODO: parallel implementation of odd-even sort */
    if (size < 2) {
        return;
    };

    // print the array
    // printf("Initial array: ");
    // print_array(T, size);

    bool sorted = false;

    // Parallel bubble sort: swap adjacent elements in ascending order until the array is sorted
    // Each iteration of the while loop consists of two phases: an even phase and an odd phase.
    while (!sorted) {
        int sorted_even = 1; 
        int sorted_odd = 1;

        // Even phase: swap elements from index 0
        // #pragma omp parallel for shared(sorted_even)
        #pragma omp parallel for reduction(&&:sorted_even)
        for (int i = 0; i < size - 1; i += 2) {
            if (T[i] > T[i + 1]) {
                uint64_t tmp = T[i];
                T[i] = T[i + 1];
                T[i + 1] = tmp;
                // #pragma omp critical
                sorted_even = 0;
            }
        }
        
        // printf("Sorted array(even): ");
        // print_array(T, size);

        // Odd phase: swap elements from index 1
        // #pragma omp parallel for shared(sorted_odd)
        #pragma omp parallel for reduction(&&:sorted_odd)

        for (int i = 1; i < size; i += 2) {
            int next_index = (i + 1) % size; 

            // In case of the last and the first element comparison, swap logic is different because the bigger value should stay at the end of the array.
            if (next_index == 0) {
                if (T[size - 1] < T[0]) { 
                    uint64_t tmp2 = T[size - 1];
                    T[size - 1] = T[0];
                    T[0] = tmp2;
                    // #pragma omp critical
                    sorted_odd = 0;
                }
            } 
            // Regular swap logic for odd phase
            else {
                if (T[i] > T[next_index]) {
                    uint64_t tmp = T[i];
                    T[i] = T[next_index];
                    T[next_index] = tmp;
                    // #pragma omp critical
                    sorted_odd = 0; 
                }
            }
        }

        // printf("Sorted array(odd): ");
        // print_array(T, size);

        // if both even and odd phases made no swaps, the array is sorted
        if (sorted_even && sorted_odd) {
            sorted = true;
        }
    }

    return;
}

int main(int argc, char **argv) {
    // Init cpu_stats to measure CPU cycles and elapsed time
    struct cpu_stats *stats = cpu_stats_init();

    unsigned int exp;

    /* the program takes one parameter N which is the size of the array to
       be sorted. The array will have size 2^N */
    if (argc != 2) {
        fprintf(stderr, "Usage: odd-even.run N \n");
        exit(-1);
    }

    uint64_t N = 1 << (atoi(argv[1]));
    /* the array to be sorted */
    uint64_t *X = (uint64_t *)malloc(N * sizeof(uint64_t));

    printf("--> Sorting an array of size %lu\n", N);
#ifdef RINIT
    printf("--> The array is initialized randomly\n");
#endif

    for (exp = 0; exp < NB_EXPERIMENTS; exp++) {
#ifdef RINIT
        init_array_random(X, N);
#else
        init_array_sequence(X, N);
#endif

        cpu_stats_begin(stats);

        sequential_oddeven_sort(X, N);

        experiments[exp] = cpu_stats_end(stats);

        /* verifying that X is properly sorted */
#ifdef RINIT
        if (!is_sorted(X, N)) {
            print_array(X, N);
            fprintf(stderr, "ERROR: the sequential sorting of the array failed\n");
            exit(-1);
        }
#else
        if (!is_sorted_sequence(X, N)) {
            print_array(X, N);
            fprintf(stderr, "ERROR: the sequential sorting of the array failed\n");
            exit(-1);
        }
#endif
    }

    println_cpu_stats_report("odd-even serial", average_report(experiments, NB_EXPERIMENTS));

    for (exp = 0; exp < NB_EXPERIMENTS; exp++) {
#ifdef RINIT
        init_array_random(X, N);
#else
        init_array_sequence(X, N);
#endif

        cpu_stats_begin(stats);

        parallel_oddeven_sort(X, N);

        experiments[exp] = cpu_stats_end(stats);

        /* verifying that X is properly sorted */
#ifdef RINIT
        if (!is_sorted(X, N)) {
            print_array(X, N);
            fprintf(stderr, "ERROR: the parallel sorting of the array failed\n");
            exit(-1);
        }
#else
        if (!is_sorted_sequence(X, N)) {
            print_array(X, N);
            fprintf(stderr, "ERROR: the parallel sorting of the array failed\n");
            exit(-1);
        }
#endif
    }

    println_cpu_stats_report("odd-even parallel", average_report(experiments, NB_EXPERIMENTS));

    /* print_array (X, N) ; */

    /* before terminating, we run one extra test of the algorithm */
    uint64_t *Y = (uint64_t *)malloc(N * sizeof(uint64_t));
    uint64_t *Z = (uint64_t *)malloc(N * sizeof(uint64_t));

#ifdef RINIT
    init_array_random(Y, N);
#else
    init_array_sequence(Y, N);
#endif

    memcpy(Z, Y, N * sizeof(uint64_t));

    sequential_oddeven_sort(Y, N);
    parallel_oddeven_sort(Z, N);

    if (!are_vector_equals(Y, Z, N)) {
        fprintf(stderr, "ERROR: sorting with the sequential and the parallel algorithm does not give the same result\n");
        exit(-1);
    }

    free(X);
    free(Y);
    free(Z);
}
