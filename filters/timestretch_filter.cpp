#include "timestretch_filter.h"
#include <cmath>
#include <stdexcept>
#include <vector>

TimestretchFilter::TimestretchFilter(double factor): factor_(factor)
{
    if(factor <= 0)
        throw std::invalid_argument("timestretch: factor must be > 0");
}

void TimestretchFilter::apply(Waveform& waveform)
{
    size_t oldSize = waveform.getSampleCount();
    if(oldSize == 0)
        return;

    auto newSize = static_cast<size_t>(std::round(oldSize * factor_));
    std::vector<int16_t> result(newSize);
    const auto& src = waveform.getSamples();

    for(size_t i = 0; i < newSize; ++i)
    {
        double pos = static_cast<double>(i) / factor_;
        auto left = static_cast<size_t>(pos);
        double frac = pos - left;

        if(left + 1 < oldSize)
        {
            result[i] = static_cast<int16_t>(src[left] * (1.0 - frac) +
                                             src[left + 1] * frac);
        }
        else
        {
            result[i] = src[std::min(left, oldSize - 1)];
        }
    }

    waveform.getSamples() = std::move(result);
}