#include "Converter.h"
#include "MassConverter.h"
#include <cmath>
#include <functional>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class CFixture
{
public:
    void AddTest(std::string name, std::function<bool()> test)
    {
        tests.emplace_back(std::move(name), std::move(test));
    }

    int Run() const
    {
        int failed = 0;
        for (const auto& test : tests)
        {
            try
            {
                if (!test.second()) throw std::runtime_error("unexpected result");
                std::cout << "[PASS] " << test.first << '\n';
            }
            catch (const std::exception& e)
            {
                ++failed;
                std::cout << "[FAIL] " << test.first << ": " << e.what() << '\n';
            }
        }
        std::cout << "Results: " << tests.size() - failed << " passed, " << failed << " failed\n";
        return failed ? 1 : 0;
    }

private:
    std::vector<std::pair<std::string, std::function<bool()>>> tests;
};

bool Near(double a, double b)
{
    return std::abs(a - b) <= 1e-9;
}

template<class F>
bool Throws(F action)
{
    try { action(); }
    catch (const std::invalid_argument&) { return true; }
    return false;
}

int main()
{
    CFixture f;
    using L = NConverter::EConversionType;
    using M = NMassConverter::EMassConversionType;
    const std::vector<double> vals{1000, 100, 10, 1000};
    for (int i = 0; i < 4; ++i)
    {
        f.AddTest("Length" + std::to_string(i), [i, vals] {
            return Near(NConverter::Convert(vals[i], static_cast<L>(i)), 1);
        });
        f.AddTest("LengthZero" + std::to_string(i), [i] {
            return Near(NConverter::Convert(0, static_cast<L>(i)), 0);
        });
    }
    f.AddTest("LengthNegative", [] { return Throws([] { NConverter::Convert(-1, L::MillimeterToMeter); }); });
    f.AddTest("LengthInvalidType", [] { return Throws([] { NConverter::Convert(1, L::UnsupportedConversion); }); });
    const std::vector<double> in{2000, 1500, 2500, 2, 1};
    const std::vector<double> out{2, 1.5, 2.5, 2000, 0.45359237};
    for (int i = 0; i < 5; ++i)
    {
        f.AddTest("Mass" + std::to_string(i), [i, in, out] {
            return Near(NMassConverter::Convert(in[i], static_cast<M>(i)), out[i]);
        });
        f.AddTest("MassZero" + std::to_string(i), [i] {
            return Near(NMassConverter::Convert(0, static_cast<M>(i)), 0);
        });
    }
    f.AddTest("MassNegative", [] { return Throws([] { NMassConverter::Convert(-1, M::PoundToKilogram); }); });
    f.AddTest("MassInvalidType", [] { return Throws([] { NMassConverter::Convert(1, static_cast<M>(999)); }); });
    f.AddTest("MassNan", [] { return Throws([] { NMassConverter::Convert(std::numeric_limits<double>::quiet_NaN(), M::GramToKilogram); }); });
    f.AddTest("MassInfinity", [] { return Throws([] { NMassConverter::Convert(std::numeric_limits<double>::infinity(), M::GramToKilogram); }); });
    return f.Run();
}
