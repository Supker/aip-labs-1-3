#pragma once

namespace NMassConverter
{
enum class EMassConversionType
{
    MilligramToGram,
    GramToKilogram,
    KilogramToTon,
    TonToKilogram,
    PoundToKilogram
};
double Convert(double val, EMassConversionType ct);
}
