#include "QuickSorter.h"

void QuickSorter::sort(std::vector<int>& arr) {
    if (arr.size() <= 1) return;
    quickSort(arr, 0, static_cast<int>(arr.size()) - 1);
}

void QuickSorter::quickSort(std::vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int QuickSorter::partition(std::vector<int>& arr, int low, int high) {
    // Median-of-three pivot: avoids worst-case O(n²) on sorted input
    int mid = low + (high - low) / 2;
    if (arr[low] > arr[mid])  std::swap(arr[low], arr[mid]);
    if (arr[low] > arr[high]) std::swap(arr[low], arr[high]);
    if (arr[mid] > arr[high]) std::swap(arr[mid], arr[high]);
    // arr[low] <= arr[mid] <= arr[high]; median is arr[mid]
    std::swap(arr[mid], arr[high]); // move pivot to end

    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (arr[j] <= pivot)
            std::swap(arr[++i], arr[j]);
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}
