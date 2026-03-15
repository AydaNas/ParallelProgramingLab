#include <omp.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#include "sorting.h"

/*
   bubble sort -- sequential, parallel --
*/

void sequential_bubble_sort(uint64_t *T, const uint64_t size) {
    /* TODO: sequential implementation of bubble sort */

    // if the size of the array is less than 2, it is already sorted
    if (size < 2){
        return;
    };
    // //print the array
    // printf("Initial array: ");
    // print_array(T, size);

    // bubble sort: swap adjacent elements in ascending order until the array is sorted
    bool sorted = false;
    while(sorted == false){
        sorted = true;
        for (int i=0; i<size-1; i++){
            if (T[i] > T[i+1]){
                uint64_t tmp = T[i];
                T[i] = T[i+1];
                T[i+1] = tmp;
                sorted = false;
            }
            
        }
        // print the array
        // printf("Sorted array: ");
        // print_array(T, size);
        
    }
    return;
}

 // TODO: bug fix
void parallel_bubble_sort(uint64_t *T, const uint64_t size) {
    if (size <= 1) return;

    // Split the array into chunks using the maximum number of threads.
    int num_threads = omp_get_max_threads();
    uint64_t chunk_size = size / num_threads;

    // Prevent chunk size of < 2 to avoid Phase 2 data races.
    if (chunk_size < 2) {
        chunk_size = 2;
        num_threads = size / 2;
        if (num_threads == 0) num_threads = 1;
    }

    int sorted = 0;

    while (!sorted) {
        sorted = 1;
        int swapped = 0;

        // Phase 1: Bubble sort in parallel on each chunk
        #pragma omp parallel for reduction(+:swapped)
        for (int t = 0; t < num_threads; t++) {
            uint64_t start = t * chunk_size;
            uint64_t end = (t + 1) * chunk_size;
            
            for (uint64_t i = start; i < end - 1; i++) {
                if (T[i] > T[i + 1]) {
                    uint64_t k = T[i];
                    T[i] = T[i + 1];
                    T[i + 1] = k;
                    // #pragma omp critical
                    swapped++;
                }
            }
        }

        // Phase 2: Swap the values at the border of each chunk.
        #pragma omp parallel for reduction(+:swapped)
        for (int t = 0; t < num_threads - 1; t++) {
            uint64_t left_border = (t + 1) * chunk_size - 1;
            uint64_t right_border = (t + 1) * chunk_size;
            
            if (left_border < size && right_border < size) {
                if (T[left_border] > T[right_border]) {
                    uint64_t k = T[left_border];
                    T[left_border] = T[right_border];
                    T[right_border] = k;
                    // #pragma omp critical
                    swapped++;
                }
            }
        }

        // Check if any swaps were made, the array is not yet sorted.
        if (swapped > 0) {
            sorted = 0;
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
        fprintf(stderr, "Usage: bubble.run N \n");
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

        sequential_bubble_sort(X, N);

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

    println_cpu_stats_report("bubble serial", average_report(experiments, NB_EXPERIMENTS));

    for (exp = 0; exp < NB_EXPERIMENTS; exp++) {
#ifdef RINIT
        init_array_random(X, N);
#else
        init_array_sequence(X, N);
#endif

        cpu_stats_begin(stats);

        parallel_bubble_sort(X, N);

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

    println_cpu_stats_report("bubble parallel", average_report(experiments, NB_EXPERIMENTS));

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

    sequential_bubble_sort(Y, N);
    parallel_bubble_sort(Z, N);

    if (!are_vector_equals(Y, Z, N)) {
        fprintf(stderr, "ERROR: sorting with the sequential and the parallel algorithm does not give the same result\n");
        exit(-1);
    }

    free(X);
    free(Y);
    free(Z);
}
