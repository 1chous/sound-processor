#pragma once
#include "i_filter.h"
#include <string>

class SilenceFilter: public IFilter
{
public:
    SilenceFilter(const std::string& unit, double start, double end);
    void apply(Waveform& waveform) override;

private:
    size_t startSample_;
    size_t silenceLength_;
};