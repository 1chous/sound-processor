#include "normalize_filter.h"
#include "utils/clamp.h"
#include <cmath>
#include <stdexcept>

NormalizeFilter::NormalizeFilter(double peak): peak_(peak)
{
    if(peak < 0 || peak > 1)
        throw std::invalid_argument("normalize: peak must be in [0, 1]");
}

void NormalizeFilter::apply(Waveform& waveform)
{
    if(waveform.getSampleCount() == 0)
        return;

    int currentPeak = 0;
    for(size_t i = 0; i < waveform.getSampleCount(); ++i)
    {
        int absVal = std::abs(static_cast<int>(waveform[i]));
        if(absVal > currentPeak)
            currentPeak = absVal;
    }

    if(currentPeak == 0)
        return;

    double scale = peak_ * 32767.0 / currentPeak;
    for(size_t i = 0; i < waveform.getSampleCount(); ++i)
        waveform[i] = clampSample(waveform[i] * scale);
}