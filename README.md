# Sorting Algorithm Benchmarker

A C++ tool that implements five sorting algorithms from scratch, verifies their correctness through a built-in test suite, and benchmarks their real-world performance across different input sizes.

## Algorithms

| Algorithm | Time Complexity | Space | Notes |
|---|---|---|---|
| Bubble Sort | O(n²) | O(1) | Early-exit optimization for sorted input |
| Insertion Sort | O(n²) | O(1) | Efficient for small or nearly-sorted data |
| Merge Sort | O(n log n) | O(n) | Stable sort, consistent performance |
| Quick Sort | O(n log n) avg | O(log n) | Median-of-three pivot to avoid worst case |
| std::sort | O(n log n) | O(log n) | Baseline: introsort hybrid in most STL implementations |

## Design

The project uses an abstract `Sorter` base class that each algorithm extends:

```
Sorter (abstract)
├── BubbleSorter
├── InsertionSorter
├── MergeSorter
├── QuickSorter
└── STLSorter
```

`Benchmark` and `TestSuite` work against the `Sorter` interface — adding a new algorithm requires only a new subclass, nothing else changes.

## Build & Run

```bash
make run
```

Or separately:

```bash
make        # compile
./bin/sort-bench
```

Requires g++ with C++17 support. Clean with `make clean`.

## Sample Output

```
  Results: 40 passed, 0 failed

  Random Input  (avg ± stddev over 10 runs)
==============================================================================
Algorithm                       n=1000             n=10000            n=100000
------------------------------------------------------------------------------
Bubble Sort            1.52 ± 0.53 ms   109.56 ± 7.83 ms             skipped
Insertion Sort         0.36 ± 0.40 ms    17.93 ± 0.76 ms             skipped
Merge Sort             0.17 ± 0.09 ms     2.15 ± 0.25 ms    23.70 ± 1.49 ms
Quick Sort             0.07 ± 0.06 ms     1.22 ± 0.22 ms    15.09 ± 1.06 ms
std::sort              0.03 ± 0.01 ms     1.11 ± 0.13 ms    13.19 ± 1.89 ms
==============================================================================

  Sorted Input  (avg ± stddev over 10 runs)
==============================================================================
Algorithm                       n=1000             n=10000            n=100000
------------------------------------------------------------------------------
Bubble Sort            0.00 ± 0.00 ms     0.02 ± 0.00 ms             skipped
Insertion Sort         0.00 ± 0.00 ms     0.02 ± 0.00 ms             skipped
Merge Sort             0.06 ± 0.01 ms     0.79 ± 0.15 ms    13.25 ± 3.62 ms
Quick Sort             0.03 ± 0.04 ms     0.30 ± 0.13 ms     4.36 ± 0.94 ms
std::sort              0.01 ± 0.00 ms     0.17 ± 0.06 ms     2.93 ± 1.02 ms
==============================================================================

  Reversed Input  (avg ± stddev over 10 runs)
==============================================================================
Algorithm                       n=1000             n=10000            n=100000
------------------------------------------------------------------------------
Bubble Sort            1.18 ± 0.70 ms    82.85 ± 3.98 ms             skipped
Insertion Sort         0.45 ± 0.18 ms    40.59 ± 2.92 ms             skipped
Merge Sort             0.08 ± 0.05 ms     1.05 ± 0.41 ms    11.82 ± 1.63 ms
Quick Sort             0.03 ± 0.00 ms     0.84 ± 0.25 ms     7.28 ± 0.87 ms
std::sort              0.01 ± 0.00 ms     0.09 ± 0.03 ms     1.39 ± 0.25 ms
==============================================================================
```

Each benchmark runs 10 iterations (plus one untimed warmup) per input size and reports the mean and standard deviation. Three input distributions expose best/worst-case behavior: Bubble Sort and Insertion Sort hit their O(n) best case on sorted input, while median-of-three QuickSort stays fast on all distributions. O(n²) algorithms are skipped at n=100,000 to avoid multi-minute runtimes.

## Project Structure

```
sorting-benchmarker/
├── include/
│   ├── Sorter.h            # Abstract base class
│   ├── BubbleSorter.h
│   ├── InsertionSorter.h
│   ├── MergeSorter.h
│   ├── QuickSorter.h
│   ├── STLSorter.h
│   ├── Benchmark.h         # Timing and table output
│   └── TestSuite.h         # Correctness tests
├── src/
│   └── *.cpp
└── Makefile
```
