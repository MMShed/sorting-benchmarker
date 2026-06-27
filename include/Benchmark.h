#pragma once
#include <vector>
#include <string>
#include "Sorter.h"

struct BenchmarkResult {
    std::string sorterName;
    std::string inputType;
    size_t inputSize;
    double avgMs;
    double minMs;
    double maxMs;
    double stddevMs;
    bool skipped;
};

class Benchmark {
public:
    static BenchmarkResult run(Sorter& sorter, const std::vector<int>& input,
                               const std::string& inputType, int runs = 10);
    static void printTable(const std::vector<BenchmarkResult>& results,
                           const std::vector<std::string>& sorterNames,
                           const std::vector<size_t>& sizes,
                           const std::string& inputType,
                           int runs);
};
