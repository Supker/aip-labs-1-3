#pragma once
#include <algorithm>
#include <numeric>
#include <random>
#include <string>
#include <vector>

inline std::vector<int> GenerateIntVector(std::size_t size, int minVal, int maxVal)
{
    std::mt19937 gen(42);
    std::uniform_int_distribution<int> dist(minVal, maxVal);
    std::vector<int> res(size);
    for (auto& val : res) val = dist(gen);
    return res;
}

inline std::vector<double> GenerateDoubleVector(std::size_t size, double minVal, double maxVal)
{
    std::mt19937 gen(42);
    std::uniform_real_distribution<double> dist(minVal, maxVal);
    std::vector<double> res(size);
    for (auto& val : res) val = dist(gen);
    return res;
}

inline std::vector<std::string> GenerateStringVector(std::size_t size, int minLen, int maxLen)
{
    std::mt19937 gen(42);
    std::uniform_int_distribution<int> len(minLen, maxLen), letter(0, 25);
    std::vector<std::string> res(size);
    for (auto& str : res)
    {
        str.resize(len(gen));
        for (auto& ch : str) ch = static_cast<char>('a' + letter(gen));
    }
    return res;
}

inline std::vector<int> GenerateData(int size, int kind)
{
    auto res = GenerateIntVector(size, 0, size);
    if (kind == 0) return res;
    std::sort(res.begin(), res.end());
    if (kind == 2) std::reverse(res.begin(), res.end());
    if (kind == 3)
    {
        std::mt19937 gen(42);
        std::uniform_int_distribution<int> pos(0, size - 1);
        for (int i = 0; i < size / 100; ++i)
            std::swap(res[pos(gen)], res[pos(gen)]);
    }
    return res;
}
