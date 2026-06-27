#pragma once
#include <vector>
#include <string>
#include <cstddef>

class Sorter {
public:
    virtual ~Sorter() = default;
    virtual void sort(std::vector<int>& arr) = 0;
    virtual std::string name() const = 0;
    virtual size_t maxInputSize() const { return SIZE_MAX; }
};
