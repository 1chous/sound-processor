#include "generator_fm_filter.h"
#include "utils/clamp.h"
#include <cmath>
#include <numbers>
#include <stdexcept>

GeneratorFmFilter::GeneratorFmFilter(double amplitude, double carrierHz,
                                     double modulationHz, double deviationHz,
                                     double durationMs)
    : amplitude_(amplitude), carrierHz_(carrierHz), modulationHz_(modulationHz),
      deviationHz_(deviationHz), durationMs_(durationMs)
{
    if(amplitude < 0 || amplitude > 1)
        throw std::invalid_argument(
            "generator fm: amplitude must be in [0, 1]");
    if(carrierHz < 0)
        throw std::invalid_argument("generator fm: carrier_hz must be >= 0");
    if(modulationHz <= 0)
        throw std::invalid_argument("generator fm: modulation_hz must be > 0");
    if(deviationHz < 0)
        throw std::invalid_argument("generator fm: deviation_hz must be >= 0");
    if(durationMs < 0)
        throw std::invalid_argument("generator fm: duration_ms must be >= 0");
}

void GeneratorFmFilter::apply(Waveform& waveform)
{
    auto count = static_cast<size_t>(
        std::round(durationMs_ / 1000.0 * Waveform::kSampleRate));

    waveform.getSamples().assign(count, 0);

    for(size_t i = 0; i < count; ++i)
    {
        double sec = static_cast<double>(i) / Waveform::kSampleRate;
        double phase =
            2.0 * std::numbers::pi * carrierHz_ * sec +
            (deviationHz_ / modulationHz_) *
                std::sin(2.0 * std::numbers::pi * modulationHz_ * sec);
        waveform[i] = clampSample(amplitude_ * 32767.0 * std::sin(phase));
    }
}