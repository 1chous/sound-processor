#pragma once
#include "i_filter.h"

class GeneratorFmFilter: public IFilter
{
public:
    GeneratorFmFilter(double amplitude, double carrierHz, double modulationHz,
                      double deviationHz, double durationMs);
    void apply(Waveform& waveform) override;

private:
    double amplitude_;
    double carrierHz_;
    double modulationHz_;
    double deviationHz_;
    double durationMs_;
};