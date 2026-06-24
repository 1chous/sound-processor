#include "lowpass_filter.h"
#include <stdexcept>
#include <vector>

LowpassFilter::LowpassFilter(int windowSize): windowSize_(windowSize)
{
    if(windowSize < 1 || windowSize % 2 == 0)
    {
        throw std::invalid_argument(
            "lowpass: window_size must be odd and >= 1");
    }
}

void LowpassFilter::apply(Waveform& waveform)
{
    int len = static_cast<int>(waveform.getSampleCount());
    if(len == 0)
        return;

    std::vector<int16_t> result(len);
    int half = windowSize_ / 2;

    for(int i = 0; i < len; ++i)
    {
        double sum = 0;
        for(int j = -half; j <= half; ++j)
        {
            int idx = i + j;
            if(idx < 0)
                idx = 0;
            if(idx >= len)
                idx = len - 1;
            sum += waveform[static_cast<size_t>(idx)];
        }
        result[static_cast<size_t>(i)] =
            static_cast<int16_t>(sum / windowSize_);
    }

    waveform.getSamples() = std::move(result);
}