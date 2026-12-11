#include "Generators.h"
#include "CountedInt.h"
#include "Sorting.h"
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[])
{
    try
    {
        if (argc != 3 || std::string(argv[1]) != "--output")
            throw std::invalid_argument("Usage: Benchmark --output <results.csv>");
        std::ofstream out(argv[2]);
        if (!out) throw std::runtime_error("Cannot open output file");
        const char* names[]{"BubbleSortClassic", "BubbleSortOptimized", "InsertionSort", "SelectionSort", "std::sort"};
        const char* kinds[]{"random", "sorted", "reverse", "almost"};
        out << "kind,size,algorithm,microseconds,comparisons,swaps,moves\n";
        for (int size : {1000, 2000, 4000, 8000})
            for (int kind = 0; kind < 4; ++kind)
            {
                const auto src = GenerateData(size, kind);
                for (int algo = 0; algo < 5; ++algo)
                {
                    auto warm = src;
                    NBenchmark::Sort(warm, algo);
                    if (!std::is_sorted(warm.begin(), warm.end()))
                        throw std::runtime_error("Warm-up sort failed");
                    double total = 0;
                    for (int rep = 0; rep < 3; ++rep)
                    {
                        auto arr = src;
                        auto start = std::chrono::steady_clock::now();
                        NBenchmark::Sort(arr, algo);
                        auto end = std::chrono::steady_clock::now();
                        if (!std::is_sorted(arr.begin(), arr.end()) || arr != warm)
                            throw std::runtime_error("Sort failed");
                        total += std::chrono::duration<double, std::micro>(end - start).count();
                    }
                    auto arr = src;
                    NBenchmark::SCounts count;
                    NBenchmark::Sort(arr, algo, &count);
                    if (algo == 4) count = NBenchmark::CountStdSort(src);
                    if (arr != warm) throw std::runtime_error("Counted sort failed");
                    out << kinds[kind] << ',' << size << ',' << names[algo] << ','
                        << std::fixed << std::setprecision(3) << total / 3 << ','
                        << count.comparisons << ',';
                    out << count.swaps << ',' << count.moves << '\n';
                    std::cout << kinds[kind] << ' ' << size << ' ' << names[algo]
                              << ": " << total / 3 << " microseconds\n";
                }
            }
        if (!out) throw std::runtime_error("Cannot write output file");
        return 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
