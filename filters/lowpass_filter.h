#pragma once
#include "i_filter.h"

class LowpassFilter: public IFilter
{
public:
    explicit LowpassFilter(int windowSize);
    void apply(Waveform& waveform) override;

private:
    int windowSize_;
};