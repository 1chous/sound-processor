#include "ampl_filter.h"
#include "utils/clamp.h"
#include <stdexcept>

AmplFilter::AmplFilter(double factor): factor_(factor)
{
    if(factor < 0)
        throw std::invalid_argument("ampl: factor must be >= 0");
}

void AmplFilter::apply(Waveform& waveform)
{
    for(size_t i = 0; i < waveform.getSampleCount(); ++i)
        waveform[i] = clampSample(waveform[i] * factor_);
}