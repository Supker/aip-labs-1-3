#include "Converter.h"
#include <cmath>
#include <stdexcept>

namespace NConverter
{
double Convert(double val, EConversionType ct)
{
    if (!std::isfinite(val) || val < 0)
        throw std::invalid_argument("Input must be finite and non-negative");
    switch (ct)
    {
    case EConversionType::MillimeterToMeter: return val / 1000;
    case EConversionType::CentimeterToMeter: return val / 100;
    case EConversionType::DecimeterToMeter: return val / 10;
    case EConversionType::MeterToKilometer: return val / 1000;
    default: throw std::invalid_argument("Invalid conversion type");
    }
}
}
