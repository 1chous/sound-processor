#include "silence_filter.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

SilenceFilter::SilenceFilter(const std::string& unit, double start, double end)
{
    if(start < 0)
        throw std::invalid_argument("silence: start must be >= 0");
    if(end < start)
        throw std::invalid_argument("silence: end must be >= start");

    double startSec = start;
    double endSec = end;
    if(unit == "ms")
    {
        startSec /= 1000.0;
        endSec /= 1000.0;
    }
    else if(unit != "sec")
    {
        throw std::invalid_argument("silence: unit must be 'sec' or 'ms'");
    }

    startSample_ =
        static_cast<size_t>(std::round(startSec * Waveform::kSampleRate));
    auto endSample =
        static_cast<size_t>(std::round(endSec * Waveform::kSampleRate));
    silenceLength_ = endSample - startSample_;
}

void SilenceFilter::apply(Waveform& waveform)
{
    auto& samples = waveform.getSamples();
    size_t oldSize = samples.size();

    if(startSample_ >= oldSize)
    {
        samples.resize(startSample_ + silenceLength_, 0);
    }
    else
    {
        samples.resize(oldSize + silenceLength_);
        std::copy_backward(
            samples.begin() + static_cast<ptrdiff_t>(startSample_),
            samples.begin() + static_cast<ptrdiff_t>(oldSize),
            samples.begin() + static_cast<ptrdiff_t>(oldSize + silenceLength_));
        std::fill(samples.begin() + static_cast<ptrdiff_t>(startSample_),
                  samples.begin() +
                      static_cast<ptrdiff_t>(startSample_ + silenceLength_),
                  static_cast<int16_t>(0));
    }
}