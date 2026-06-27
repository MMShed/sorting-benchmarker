#pragma once
#include "Sorter.h"
#include <algorithm>

class STLSorter : public Sorter {
public:
    void sort(std::vector<int>& arr) override { std::sort(arr.begin(), arr.end()); }
    std::string name() const override { return "std::sort"; }
};
