#include "wav_reader.h"

#include <cstdint>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

// Delete the alignment only for our structures
#pragma pack(push, 1)

struct RiffHeader
{
    char chunkId[4];     // "RIFF"
    uint32_t chunkSize;  // размер всего файла - 8
    char format[4];      // "WAVE"
};

struct FmtChunk
{
    char chunkId[4];         // "fmt "
    uint32_t chunkSize;      // 16
    uint16_t audioFormat;    // 1 for PCM
    uint16_t numChannels;    // 1
    uint32_t sampleRate;     // 44100
    uint32_t byteRate;       // 88200
    uint16_t blockAlign;     // 2
    uint16_t bitsPerSample;  // 16
};

struct ChunkHeader
{
    char chunkId[4];
    uint32_t chunkSize;
};

#pragma pack(pop)

bool idEquals(const char* chunkId, const char* expected)
{
    return std::memcmp(chunkId, expected, 4) == 0;
}

}  // namespace

Waveform WavReader::read(const char* path)
{
    if(path == nullptr)
        throw std::runtime_error("WavReader: null path");

    // Binary for Windows text files newlines (\r\n)
    std::ifstream file(path, std::ios::binary);
    if(!file)
    {
        throw std::runtime_error(std::string("WavReader: cannot open file: ") +
                                 path);
    }

    // 1. RIFF header
    RiffHeader riff;
    file.read(reinterpret_cast<char*>(&riff), sizeof(riff));
    if(!file)
        throw std::runtime_error("WavReader: cannot read RIFF header");
    if(!idEquals(riff.chunkId, "RIFF"))
        throw std::runtime_error("WavReader: not a RIFF file");
    if(!idEquals(riff.format, "WAVE"))
        throw std::runtime_error("WavReader: not a WAVE file");

    // 2. fmt chunk
    FmtChunk fmt;
    file.read(reinterpret_cast<char*>(&fmt), sizeof(fmt));
    if(!file)
        throw std::runtime_error("WavReader: cannot read fmt chunk");
    if(!idEquals(fmt.chunkId, "fmt "))
        throw std::runtime_error("WavReader: missing fmt chunk");
    if(fmt.audioFormat != 1)
        throw std::runtime_error("WavReader: only PCM format is supported");
    if(fmt.numChannels != Waveform::NUM_CHANNELS)
        throw std::runtime_error("WavReader: only mono is supported");
    if(fmt.sampleRate != Waveform::SAMPLE_RATE)
        throw std::runtime_error("WavReader: only 44100 Hz is supported");
    if(fmt.bitsPerSample != Waveform::BITS_PER_SAMPLE)
    {
        throw std::runtime_error(
            "WavReader: only 16-bit samples are supported");
    }

    // If fmt-chunk has more than 16 bytes (extended), skip the tail
    if(fmt.chunkSize > 16)
    {
        file.seekg(fmt.chunkSize - 16, std::ios::cur);
        if(!file)
            throw std::runtime_error("WavReader: cannot skip fmt extension");
    }

    // 3. Seek for the data chunk
    ChunkHeader chunkHeader;
    while(true)
    {
        file.read(reinterpret_cast<char*>(&chunkHeader), sizeof(chunkHeader));
        if(!file)
            throw std::runtime_error("WavReader: cannot find data chunk");
        if(idEquals(chunkHeader.chunkId, "data"))
            break;
        // skip chunk if it is not data chunk
        file.seekg(chunkHeader.chunkSize, std::ios::cur);
        if(!file)
            throw std::runtime_error("WavReader: error skipping chunk");
    }

    // 4. Read samples
    const size_t NUM_SAMPLES = chunkHeader.chunkSize / sizeof(int16_t);
    std::vector<int16_t> samples(NUM_SAMPLES);
    file.read(reinterpret_cast<char*>(samples.data()), chunkHeader.chunkSize);
    if(!file)
        throw std::runtime_error("WavReader: cannot read sample data");

    return Waveform(std::move(samples));
}
