#pragma once
#include "i_filter.h"

class GeneratorAmFilter: public IFilter
{
public:
    GeneratorAmFilter(double amplitude, double carrierHz, double modulationHz,
                      double depth, double durationMs);
    void apply(Waveform& waveform) override;

private:
    double amplitude_;
    double carrierHz_;
    double modulationHz_;
    double depth_;
    double durationMs_;
};