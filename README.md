# Parallel Programming Lab: Sorting with OpenMP

Sequential and **parallel sorting algorithms in C with OpenMP**, with performance measurement and plots comparing execution times.

## Algorithms

- Bubble sort (sequential and parallel)
- Odd-even transposition sort
- Merge sort (task-based parallelism)
- `qsort` baseline

## 📊 Results

| Bubble sort | Odd-even sort |
|---|---|
| ![Bubble sort timings](sorting_algorithms/plot_bubble.png) | ![Odd-even sort timings](sorting_algorithms/plot_odd-even.png) |

## 🚀 Build and run

```bash
cd sorting_algorithms
make            # builds bubble.run, mergesort.run, odd-even.run (gcc -fopenmp)
./run.sh        # builds, runs and plots the timings (needs Python + matplotlib)
```

## 🛠️ Tech stack

C · OpenMP · gcc · Make · Python (matplotlib) for plots
