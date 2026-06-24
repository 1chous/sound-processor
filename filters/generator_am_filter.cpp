#include "generator_am_filter.h"
#include "utils/clamp.h"
#include <cmath>
#include <numbers>
#include <stdexcept>

GeneratorAmFilter::GeneratorAmFilter(double amplitude, double carrierHz,
                                     double modulationHz, double depth,
                                     double durationMs)
    : amplitude_(amplitude), carrierHz_(carrierHz), modulationHz_(modulationHz),
      depth_(depth), durationMs_(durationMs)
{
    if(amplitude < 0 || amplitude > 1)
        throw std::invalid_argument(
            "generator am: amplitude must be in [0, 1]");
    if(carrierHz < 0)
        throw std::invalid_argument("generator am: carrier_hz must be >= 0");
    if(modulationHz < 0)
        throw std::invalid_argument("generator am: modulation_hz must be >= 0");
    if(depth < 0 || depth > 1)
        throw std::invalid_argument("generator am: depth must be in [0, 1]");
    if(durationMs < 0)
        throw std::invalid_argument("generator am: duration_ms must be >= 0");
}

void GeneratorAmFilter::apply(Waveform& waveform)
{
    auto count = static_cast<size_t>(
        std::round(durationMs_ / 1000.0 * Waveform::kSampleRate));

    waveform.getSamples().assign(count, 0);

    for(size_t i = 0; i < count; ++i)
    {
        double sec = static_cast<double>(i) / Waveform::kSampleRate;
        double envelope = 1.0 + depth_ * std::sin(2.0 * std::numbers::pi *
                                                  modulationHz_ * sec);
        double carrier = std::sin(2.0 * std::numbers::pi * carrierHz_ * sec);
        waveform[i] = clampSample(amplitude_ * 32767.0 * envelope * carrier);
    }
}