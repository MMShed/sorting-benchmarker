#pragma once
#include "Sorter.h"

class BubbleSorter : public Sorter {
public:
    void sort(std::vector<int>& arr) override;
    std::string name() const override { return "Bubble Sort"; }
    size_t maxInputSize() const override { return 10000; }
};
