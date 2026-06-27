#pragma once
#include "Sorter.h"

class QuickSorter : public Sorter {
public:
    void sort(std::vector<int>& arr) override;
    std::string name() const override { return "Quick Sort"; }

private:
    void quickSort(std::vector<int>& arr, int low, int high);
    int partition(std::vector<int>& arr, int low, int high);
};
