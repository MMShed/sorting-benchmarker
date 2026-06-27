#include "Benchmark.h"
#include <chrono>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <limits>

BenchmarkResult Benchmark::run(Sorter& sorter, const std::vector<int>& input,
                               const std::string& inputType, int runs) {
    BenchmarkResult result;
    result.sorterName = sorter.name();
    result.inputType  = inputType;
    result.inputSize  = input.size();

    if (input.size() > sorter.maxInputSize()) {
        result.skipped = true;
        result.avgMs = result.minMs = result.maxMs = result.stddevMs = 0.0;
        return result;
    }

    result.skipped = false;
    result.minMs = std::numeric_limits<double>::max();
    result.maxMs = 0.0;

    // warmup — one untimed run to bring data into CPU cache
    { std::vector<int> arr = input; sorter.sort(arr); }

    double sum = 0.0, sumSq = 0.0;
    for (int r = 0; r < runs; ++r) {
        std::vector<int> arr = input;
        auto start = std::chrono::high_resolution_clock::now();
        sorter.sort(arr);
        auto end = std::chrono::high_resolution_clock::now();
        double ms = std::chrono::duration<double, std::milli>(end - start).count();
        sum   += ms;
        sumSq += ms * ms;
        if (ms < result.minMs) result.minMs = ms;
        if (ms > result.maxMs) result.maxMs = ms;
    }

    result.avgMs    = sum / runs;
    double variance = (sumSq / runs) - (result.avgMs * result.avgMs);
    result.stddevMs = std::sqrt(variance > 0.0 ? variance : 0.0);
    return result;
}

void Benchmark::printTable(const std::vector<BenchmarkResult>& results,
                           const std::vector<std::string>& sorterNames,
                           const std::vector<size_t>& sizes,
                           const std::string& inputType,
                           int runs) {
    const int nameCol = 18;
    const int dataCol = 20;
    const int totalW  = nameCol + dataCol * static_cast<int>(sizes.size());

    std::cout << "\n" << std::string(totalW, '=') << "\n";
    std::cout << "  " << inputType << " Input"
              << "  (avg \xc2\xb1 stddev over " << runs << " runs)\n";
    std::cout << std::string(totalW, '=') << "\n";

    std::cout << std::left << std::setw(nameCol) << "Algorithm";
    for (size_t sz : sizes) {
        std::ostringstream hdr;
        hdr << "n=" << sz;
        std::cout << std::right << std::setw(dataCol) << hdr.str();
    }
    std::cout << "\n" << std::string(totalW, '-') << "\n";

    for (const std::string& sname : sorterNames) {
        std::cout << std::left << std::setw(nameCol) << sname;
        for (size_t sz : sizes) {
            std::string cell = "N/A";
            for (const BenchmarkResult& r : results) {
                if (r.sorterName == sname && r.inputSize == sz && r.inputType == inputType) {
                    if (r.skipped) {
                        cell = "skipped";
                    } else {
                        std::ostringstream oss;
                        oss << std::fixed << std::setprecision(2)
                            << r.avgMs << " \xc2\xb1 " << r.stddevMs << " ms";
                        cell = oss.str();
                    }
                    break;
                }
            }
            std::cout << std::right << std::setw(dataCol) << cell;
        }
        std::cout << "\n";
    }

    std::cout << std::string(totalW, '=') << "\n";
}
