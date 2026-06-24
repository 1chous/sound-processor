#pragma once
#include "i_filter.h"

class NormalizeFilter: public IFilter
{
public:
    explicit NormalizeFilter(double peak = 1.0);
    void apply(Waveform& waveform) override;

private:
    double peak_;
};