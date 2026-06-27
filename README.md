# Sorting Algorithm Benchmarker

A C++ tool that implements five sorting algorithms from scratch, validates correctness across 40 test cases, and benchmarks performance across three input distributions (random, sorted, reversed) to expose best- and worst-case behavior in practice.

## Algorithms

| Algorithm      | Average      | Worst        | Space    | Notes                                        |
|----------------|--------------|--------------|----------|----------------------------------------------|
| Bubble Sort    | O(n²)        | O(n²)        | O(1)     | Early-exit on sorted input (O(n) best case)  |
| Insertion Sort | O(n²)        | O(n²)        | O(1)     | O(n) best case; fast on nearly-sorted data   |
| Merge Sort     | O(n log n)   | O(n log n)   | O(n)     | Stable; performance is input-independent     |
| Quick Sort     | O(n log n)   | O(n²)        | O(log n) | Median-of-three pivot eliminates worst case  |
| std::sort      | O(n log n)   | O(n log n)   | O(log n) | Baseline: IntroSort hybrid (GCC libstdc++)   |

## Design

An abstract `Sorter` base class defines the interface each algorithm implements:

```
Sorter (abstract)
├── BubbleSorter
├── InsertionSorter
├── MergeSorter
├── QuickSorter
└── STLSorter
```

`Benchmark` and `TestSuite` only ever interact with the `Sorter` interface — adding a new algorithm requires one new subclass and nothing else changes.

## Build & Run

Requires g++ with C++17 support.

```bash
make run     # compile and run
make         # compile only
make clean   # remove build artifacts
```

The binary is written to `bin/sort-bench`.

## Sample Output

```
============================================
   Sorting Algorithm Benchmarker
============================================

  TEST SUITE
============================================================
  [PASS] Bubble Sort       Empty array
  [PASS] Bubble Sort       Already sorted
  ...
  Results: 40 passed, 0 failed

Running benchmarks...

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

Each benchmark runs one untimed warmup pass followed by 10 timed iterations, reporting mean and standard deviation. O(n²) algorithms are skipped at n=100,000 to avoid multi-minute runtimes.

## Key Observations

**Bubble Sort and Insertion Sort are O(n) on sorted input.** Both show ~0ms at n=10,000. Bubble Sort's early-exit detects no swaps and stops after one pass; Insertion Sort's inner loop never executes when each element is already in place.

**Median-of-three pivot makes sorted input QuickSort's *best* case, not its worst.** Naive QuickSort degrades to O(n²) on sorted arrays because the pivot always lands at one end. With median-of-three, the pivot is close to the true median, producing near-even splits — 4.36ms vs 15.09ms at n=100,000 (3.5× faster than random).

**Merge Sort's time is input-independent.** It divides and merges unconditionally, so all three distributions produce similar results. The tradeoff is O(n) extra memory and slightly higher constant factors than QuickSort.

**std::sort dominates on nearly-ordered data.** GCC's IntroSort switches to Insertion Sort for small subarrays and HeapSort if recursion depth exceeds 2·log(n). On reversed input at n=100,000 it runs in 1.39ms — nearly 5× faster than this QuickSort implementation — because Insertion Sort's branch predictor overhead disappears when the data is structured.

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
│   ├── Benchmark.h         # Timing and statistical reporting
│   └── TestSuite.h         # Correctness test runner
├── src/
│   └── *.cpp
└── Makefile
```
