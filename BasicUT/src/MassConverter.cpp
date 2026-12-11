#include "MassConverter.h"
#include <cmath>
#include <stdexcept>

namespace NMassConverter
{
double Convert(double val, EMassConversionType ct)
{
    if (!std::isfinite(val) || val < 0)
        throw std::invalid_argument("Input must be finite and non-negative");
    switch (ct)
    {
    case EMassConversionType::MilligramToGram: return val / 1000;
    case EMassConversionType::GramToKilogram: return val / 1000;
    case EMassConversionType::KilogramToTon: return val / 1000;
    case EMassConversionType::TonToKilogram: return val * 1000;
    case EMassConversionType::PoundToKilogram: return val * 0.45359237;
    default: throw std::invalid_argument("Invalid mass conversion type");
    }
}
}
