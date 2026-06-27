#pragma once
#include "Sorter.h"

class MergeSorter : public Sorter {
public:
    void sort(std::vector<int>& arr) override;
    std::string name() const override { return "Merge Sort"; }

private:
    void mergeSort(std::vector<int>& arr, int left, int right);
    void merge(std::vector<int>& arr, int left, int mid, int right);
};
