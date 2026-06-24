#pragma once
#include <cstdint>
#include <vector>

class Waveform
{
public:
    static constexpr uint32_t kSampleRate = 44100;
    static constexpr uint16_t kBitsPerSample = 16;
    static constexpr uint16_t kNumChannels = 1;

    Waveform() = default;
    explicit Waveform(size_t sampleCount);
    explicit Waveform(std::vector<int16_t> samples);

    int16_t& operator[](size_t index) { return samples_[index]; }
    const int16_t& operator[](size_t index) const { return samples_[index]; }

    size_t getSampleCount() const { return samples_.size(); }
    double getDuration() const;

    std::vector<int16_t>& getSamples() { return samples_; }
    const std::vector<int16_t>& getSamples() const { return samples_; }

    void resize(size_t newSize) { samples_.resize(newSize); }

private:
    std::vector<int16_t> samples_;
};