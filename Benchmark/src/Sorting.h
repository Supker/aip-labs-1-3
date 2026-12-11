#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>

namespace NBenchmark
{
struct SCounts
{
    std::uint64_t comparisons = 0;
    std::uint64_t swaps = 0;
    std::uint64_t moves = 0;
};

template<class T>
void BubbleSortClassic(std::vector<T>& arr, SCounts* count = nullptr)
{
    if (arr.size() < 2) return;
    for (std::size_t i = 0; i + 1 < arr.size(); ++i)
        for (std::size_t j = 0; j + 1 < arr.size(); ++j)
        {
            if (count) ++count->comparisons;
            if (arr[j] > arr[j + 1])
            {
                std::swap(arr[j], arr[j + 1]);
                if (count) ++count->swaps;
            }
        }
}

template<class T>
void BubbleSortOptimized(std::vector<T>& arr, SCounts* count = nullptr)
{
    if (arr.size() < 2) return;
    for (std::size_t i = 0; i + 1 < arr.size(); ++i)
    {
        bool changed = false;
        for (std::size_t j = 0; j < arr.size() - 1 - i; ++j)
        {
            if (count) ++count->comparisons;
            if (arr[j] > arr[j + 1])
            {
                std::swap(arr[j], arr[j + 1]);
                if (count) ++count->swaps;
                changed = true;
            }
        }
        if (!changed) break;
    }
}

template<class T>
void InsertionSort(std::vector<T>& arr, SCounts* count = nullptr)
{
    for (std::size_t i = 1; i < arr.size(); ++i)
    {
        T val = arr[i];
        if (count) ++count->moves;
        std::size_t j = i;
        while (j > 0)
        {
            if (count) ++count->comparisons;
            if (!(arr[j - 1] > val)) break;
            arr[j] = arr[j - 1];
            if (count) ++count->moves;
            --j;
        }
        arr[j] = val;
        if (count) ++count->moves;
    }
}

template<class T>
void SelectionSort(std::vector<T>& arr, SCounts* count = nullptr)
{
    for (std::size_t i = 0; i + 1 < arr.size(); ++i)
    {
        std::size_t pos = i;
        for (std::size_t j = i + 1; j < arr.size(); ++j)
        {
            if (count) ++count->comparisons;
            if (arr[j] < arr[pos]) pos = j;
        }
        if (pos != i)
        {
            std::swap(arr[i], arr[pos]);
            if (count) ++count->swaps;
        }
    }
}

template<class T>
void StdSort(std::vector<T>& arr, SCounts* count = nullptr)
{
    std::sort(arr.begin(), arr.end(), [count](const T& a, const T& b) {
        if (count) ++count->comparisons;
        return a < b;
    });
}

template<class T>
void Sort(std::vector<T>& arr, int algo, SCounts* count = nullptr)
{
    switch (algo)
    {
    case 0: BubbleSortClassic(arr, count); break;
    case 1: BubbleSortOptimized(arr, count); break;
    case 2: InsertionSort(arr, count); break;
    case 3: SelectionSort(arr, count); break;
    case 4: StdSort(arr, count); break;
    }
}
}
