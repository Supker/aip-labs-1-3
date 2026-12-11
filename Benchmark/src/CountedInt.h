#pragma once
#include "Sorting.h"
#include <stdexcept>

namespace NBenchmark
{
struct SCountedInt
{
    int val;
    inline static SCounts* count = nullptr;
    explicit SCountedInt(int val) : val(val) {}
    SCountedInt(const SCountedInt& other) : val(other.val) { if (count) ++count->moves; }
    SCountedInt(SCountedInt&& other) noexcept : val(other.val) { if (count) ++count->moves; }
    SCountedInt& operator=(const SCountedInt& other)
    {
        val = other.val;
        if (count) ++count->moves;
        return *this;
    }
    SCountedInt& operator=(SCountedInt&& other) noexcept
    {
        val = other.val;
        if (count) ++count->moves;
        return *this;
    }
    bool operator<(const SCountedInt& other) const
    {
        if (count) ++count->comparisons;
        return val < other.val;
    }
    friend void swap(SCountedInt& a, SCountedInt& b) noexcept
    {
        std::swap(a.val, b.val);
        if (count) ++count->swaps;
    }
};

inline SCounts CountStdSort(const std::vector<int>& src)
{
    std::vector<SCountedInt> arr;
    arr.reserve(src.size());
    for (int val : src) arr.emplace_back(val);
    SCounts count;
    SCountedInt::count = &count;
    std::sort(arr.begin(), arr.end());
    SCountedInt::count = nullptr;
    for (std::size_t i = 1; i < arr.size(); ++i)
        if (arr[i].val < arr[i - 1].val) throw std::runtime_error("Counted std::sort failed");
    return count;
}
}
