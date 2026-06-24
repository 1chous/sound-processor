#pragma once
#include "i_filter.h"

class AmplFilter: public IFilter
{
public:
    explicit AmplFilter(double factor);
    void apply(Waveform& waveform) override;

private:
    double factor_;
};