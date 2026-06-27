#include <iostream>
#include <vector>
#include <memory>
#include <random>
#include <algorithm>
#include <functional>

#include "BubbleSorter.h"
#include "InsertionSorter.h"
#include "MergeSorter.h"
#include "QuickSorter.h"
#include "STLSorter.h"
#include "Benchmark.h"
#include "TestSuite.h"

static std::vector<int> randomVector(size_t n, unsigned seed = 42) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(1, 1'000'000);
    std::vector<int> v(n);
    std::generate(v.begin(), v.end(), [&]() { return dist(rng); });
    return v;
}

static std::vector<int> sortedVector(size_t n) {
    auto v = randomVector(n);
    std::sort(v.begin(), v.end());
    return v;
}

static std::vector<int> reversedVector(size_t n) {
    auto v = sortedVector(n);
    std::reverse(v.begin(), v.end());
    return v;
}

int main() {
    std::cout << "\n"
              << "============================================\n"
              << "   Sorting Algorithm Benchmarker\n"
              << "============================================\n";

    std::vector<std::unique_ptr<Sorter>> sorters;
    sorters.push_back(std::make_unique<BubbleSorter>());
    sorters.push_back(std::make_unique<InsertionSorter>());
    sorters.push_back(std::make_unique<MergeSorter>());
    sorters.push_back(std::make_unique<QuickSorter>());
    sorters.push_back(std::make_unique<STLSorter>());

    std::vector<Sorter*> ptrs;
    for (auto& s : sorters) ptrs.push_back(s.get());
    TestSuite suite;
    suite.runAll(ptrs);

    const std::vector<size_t> sizes = {1'000, 10'000, 100'000};
    const int runs = 10;

    struct InputSet {
        std::string name;
        std::function<std::vector<int>(size_t)> generate;
    };
    const InputSet inputSets[] = {
        {"Random",   [](size_t n) { return randomVector(n); }},
        {"Sorted",   sortedVector},
        {"Reversed", reversedVector},
    };

    std::vector<std::string> names;
    for (auto& s : sorters) names.push_back(s->name());

    std::vector<BenchmarkResult> results;
    std::cout << "\nRunning benchmarks...\n";

    for (const InputSet& is : inputSets) {
        for (size_t sz : sizes) {
            std::vector<int> data = is.generate(sz);
            for (auto& s : sorters)
                results.push_back(Benchmark::run(*s, data, is.name, runs));
        }
    }

    for (const InputSet& is : inputSets)
        Benchmark::printTable(results, names, sizes, is.name, runs);

    std::cout << "\n";
    return 0;
}
