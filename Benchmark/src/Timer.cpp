#include "Timer.h"
#include <iostream>
#include <utility>

namespace NBenchmark
{
CTimer::CTimer(std::string label)
    : label(std::move(label)), start(std::chrono::steady_clock::now())
{
}

CTimer::~CTimer()
{
    auto end = std::chrono::steady_clock::now();
    std::cout << label << ": "
              << std::chrono::duration<double, std::micro>(end - start).count()
              << " microseconds\n";
}
}
