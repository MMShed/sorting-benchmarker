#include "TestSuite.h"
#include <iostream>
#include <iomanip>

void TestSuite::runAll(const std::vector<Sorter*>& sorters) {
    const int totalW = 60;
    std::cout << "\n" << std::string(totalW, '=') << "\n";
    std::cout << "  TEST SUITE\n";
    std::cout << std::string(totalW, '=') << "\n";

    auto testCases = buildTestCases();

    for (Sorter* sorter : sorters) {
        for (const TestCase& tc : testCases) {
            std::vector<int> arr = tc.input;
            sorter->sort(arr);
            report(sorter->name(), tc.name, arr == tc.expected);
        }
    }

    std::cout << std::string(totalW, '-') << "\n";
    std::cout << "  Results: " << passed_ << " passed, " << failed_ << " failed\n";
    std::cout << std::string(totalW, '=') << "\n";
}

std::vector<TestSuite::TestCase> TestSuite::buildTestCases() {
    return {
        {"Empty array",     {},                    {}},
        {"Single element",  {42},                  {42}},
        {"Already sorted",  {1, 2, 3, 4, 5},       {1, 2, 3, 4, 5}},
        {"Reverse sorted",  {5, 4, 3, 2, 1},       {1, 2, 3, 4, 5}},
        {"With duplicates", {3, 1, 4, 1, 5, 9, 2, 6, 5}, {1, 1, 2, 3, 4, 5, 5, 6, 9}},
        {"All same",        {7, 7, 7, 7},          {7, 7, 7, 7}},
        {"Two elements",    {2, 1},                {1, 2}},
        {"Negatives",       {-3, 1, -1, 4, 0},    {-3, -1, 0, 1, 4}},
    };
}

void TestSuite::report(const std::string& sorterName,
                       const std::string& testName,
                       bool passed) {
    std::cout << "  [" << (passed ? "PASS" : "FAIL") << "] "
              << std::left << std::setw(16) << sorterName
              << "  " << testName << "\n";
    if (passed) ++passed_;
    else        ++failed_;
}
