#include "generator_sin_filter.h"
#include "utils/clamp.h"
#include <cmath>
#include <numbers>
#include <stdexcept>

GeneratorSinFilter::GeneratorSinFilter(double frequencyHz, double durationMs)
    : frequencyHz_(frequencyHz), durationMs_(durationMs)
{
    if(frequencyHz < 0)
        throw std::invalid_argument("generator sin: frequency_hz must be >= 0");
    if(durationMs < 0)
        throw std::invalid_argument("generator sin: duration_ms must be >= 0");
}

void GeneratorSinFilter::apply(Waveform& waveform)
{
    auto count = static_cast<size_t>(
        std::round(durationMs_ / 1000.0 * Waveform::kSampleRate));

    waveform.getSamples().assign(count, 0);

    for(size_t i = 0; i < count; ++i)
    {
        double sec = static_cast<double>(i) / Waveform::kSampleRate;
        waveform[i] = clampSample(
            32767.0 * std::sin(2.0 * std::numbers::pi * frequencyHz_ * sec));
    }
}