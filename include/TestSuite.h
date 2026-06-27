#pragma once
#include <vector>
#include <string>
#include "Sorter.h"

class TestSuite {
public:
    void runAll(const std::vector<Sorter*>& sorters);

private:
    struct TestCase {
        std::string name;
        std::vector<int> input;
        std::vector<int> expected;
    };

    std::vector<TestCase> buildTestCases();
    void report(const std::string& sorterName, const std::string& testName, bool passed);

    int passed_ = 0;
    int failed_ = 0;
};
