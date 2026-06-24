#pragma once
#include "i_filter.h"

class GeneratorSinFilter: public IFilter
{
public:
    GeneratorSinFilter(double frequencyHz, double durationMs);
    void apply(Waveform& waveform) override;

private:
    double frequencyHz_;
    double durationMs_;
};