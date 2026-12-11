#pragma once
#include <chrono>
#include <string>

namespace NBenchmark
{
class CTimer
{
public:
    explicit CTimer(std::string label);
    ~CTimer();
private:
    std::string label;
    std::chrono::steady_clock::time_point start;
};
}
