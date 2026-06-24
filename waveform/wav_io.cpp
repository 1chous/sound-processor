#include "wav_io.h"
#include "wav_header.h"
#include <cstring>
#include <fstream>
#include <stdexcept>

Waveform WavReader::read(const std::string& filename)
{
    std::ifstream file(filename, std::ios::binary);
    if(!file)
        throw std::runtime_error("Cannot open file: " + filename);

    RiffHeader riff{};
    file.read(reinterpret_cast<char*>(&riff), sizeof(riff));
    if(!file || std::memcmp(riff.chunkId, "RIFF", 4) != 0 ||
       std::memcmp(riff.format, "WAVE", 4) != 0)
    {
        throw std::runtime_error("Not a WAV file");
    }

    FmtSubchunk fmt{};
    file.read(reinterpret_cast<char*>(&fmt), sizeof(fmt));
    if(!file || std::memcmp(fmt.subchunkId, "fmt ", 4) != 0)
        throw std::runtime_error("Missing fmt chunk");

    if(fmt.audioFormat != 1)
        throw std::runtime_error("Only PCM supported");
    if(fmt.numChannels != 1)
        throw std::runtime_error("Only mono supported");
    if(fmt.sampleRate != 44100)
        throw std::runtime_error("Sample rate must be 44100");
    if(fmt.bitsPerSample != 16)
        throw std::runtime_error("Only 16-bit supported");

    DataSubchunkHeader dataHeader{};
    while(true)
    {
        file.read(reinterpret_cast<char*>(&dataHeader), sizeof(dataHeader));
        if(!file)
            throw std::runtime_error("Missing data chunk");
        if(std::memcmp(dataHeader.subchunkId, "data", 4) == 0)
            break;
        file.seekg(dataHeader.subchunkSize, std::ios::cur);
    }

    size_t sampleCount = dataHeader.subchunkSize / sizeof(int16_t);
    Waveform waveform(sampleCount);

    file.read(reinterpret_cast<char*>(waveform.getSamples().data()),
              dataHeader.subchunkSize);
    if(!file)
        throw std::runtime_error("Failed to read samples");

    return waveform;
}

void WavWriter::write(const std::string& filename, const Waveform& waveform)
{
    std::ofstream file(filename, std::ios::binary);
    if(!file)
        throw std::runtime_error("Cannot create file: " + filename);

    uint32_t dataSize = waveform.getSampleCount() * sizeof(int16_t);

    RiffHeader riff{};
    std::memcpy(riff.chunkId, "RIFF", 4);
    riff.chunkSize =
        4 + sizeof(FmtSubchunk) + sizeof(DataSubchunkHeader) + dataSize;
    std::memcpy(riff.format, "WAVE", 4);

    FmtSubchunk fmt{};
    std::memcpy(fmt.subchunkId, "fmt ", 4);
    fmt.subchunkSize = 16;
    fmt.audioFormat = 1;
    fmt.numChannels = 1;
    fmt.sampleRate = 44100;
    fmt.bitsPerSample = 16;
    fmt.blockAlign = fmt.numChannels * (fmt.bitsPerSample / 8);
    fmt.byteRate = fmt.sampleRate * fmt.blockAlign;

    DataSubchunkHeader dataHeader{};
    std::memcpy(dataHeader.subchunkId, "data", 4);
    dataHeader.subchunkSize = dataSize;

    file.write(reinterpret_cast<const char*>(&riff), sizeof(riff));
    file.write(reinterpret_cast<const char*>(&fmt), sizeof(fmt));
    file.write(reinterpret_cast<const char*>(&dataHeader), sizeof(dataHeader));
    file.write(reinterpret_cast<const char*>(waveform.getSamples().data()),
               dataSize);
}