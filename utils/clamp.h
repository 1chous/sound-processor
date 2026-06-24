#pragma once
#include <cstdint>

inline int16_t clampSample(double value)
{
    if(value > 32767.0)
        return 32767;
    if(value < -32768.0)
        return -32768;
    return static_cast<int16_t>(value);
}