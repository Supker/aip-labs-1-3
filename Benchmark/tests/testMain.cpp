#include "Generators.h"
#include "Sorting.h"
#include "Timer.h"
#include <iostream>
#include <vector>

template<class T>
bool Check(const std::vector<T>& src)
{
    auto expected = src;
    std::sort(expected.begin(), expected.end());
    for (int algo = 0; algo < 5; ++algo)
    {
        auto arr = src;
        {
            NBenchmark::CTimer timer("algorithm " + std::to_string(algo));
            NBenchmark::Sort(arr, algo);
        }
        if (!std::is_sorted(arr.begin(), arr.end()) || arr != expected) return false;
    }
    return true;
}

int SortIntVector(std::size_t size, int minVal, int maxVal)
{
    return Check(GenerateIntVector(size, minVal, maxVal)) ? 0 : 1;
}

int main()
{
    int failed = 0, passed = 0;
    auto run = [&](const std::string& name, bool res) {
        std::cout << (res ? "[PASS] " : "[FAIL] ") << name << '\n';
        res ? ++passed : ++failed;
    };
    run("empty", Check(std::vector<int>{}));
    run("one", Check(std::vector<int>{1}));
    run("two", Check(std::vector<int>{2, 1}));
    run("duplicates", Check(std::vector<int>{3, 1, 3, 1, 0, -2}));
    run("int", SortIntVector(1000, -100, 100) == 0);
    run("double", Check(GenerateDoubleVector(200, -100, 100)));
    run("string", Check(GenerateStringVector(200, 1, 20)));
    for (int kind = 1; kind < 4; ++kind)
        run("order" + std::to_string(kind), Check(GenerateData(300, kind)));
    std::cout << "Results: " << passed << " passed, " << failed << " failed\n";
    return failed ? 1 : 0;
}
