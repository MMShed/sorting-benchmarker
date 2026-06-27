#pragma once
#include "Sorter.h"

class InsertionSorter : public Sorter {
public:
    void sort(std::vector<int>& arr) override;
    std::string name() const override { return "Insertion Sort"; }
    size_t maxInputSize() const override { return 10000; }
};
