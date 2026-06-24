#include "waveform.h"

Waveform::Waveform(size_t sampleCount): samples_(sampleCount, 0) {}

Waveform::Waveform(std::vector<int16_t> samples): samples_(std::move(samples))
{
}

double Waveform::getDuration() const
{
    return static_cast<double>(samples_.size()) / kSampleRate;
}