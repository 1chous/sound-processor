#pragma once
#include "i_filter.h"

class TimestretchFilter: public IFilter
{
public:
    explicit TimestretchFilter(double factor);
    void apply(Waveform& waveform) override;

private:
    double factor_;
};