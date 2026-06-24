#pragma once
#include "waveform.h"
#include <string>

class WavReader
{
public:
    static Waveform read(const std::string& filename);
};

class WavWriter
{
public:
    static void write(const std::string& filename, const Waveform& waveform);
};