#include "wav_writer.h"
#include "waveform.h"

#include <cstdint>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>

namespace {

#pragma pack(push, 1)

struct RiffHeader
{
    char chunkId[4];
    uint32_t chunkSize;
    char format[4];
};

struct FmtChunk
{
    char chunkId[4];
    uint32_t chunkSize;
    uint16_t audioFormat;
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
};

struct DataChunkHeader
{
    char chunkId[4];
    uint32_t chunkSize;
};

#pragma pack(pop)

}  // namespace

void WavWriter::write(const char* path, const Waveform& waveform)
{
    if(path == nullptr)
        throw std::runtime_error("WavWriter: null path");

    std::ofstream file(path, std::ios::binary);
    if(!file)
    {
        throw std::runtime_error(std::string("WavWriter: cannot open file: ") +
                                 path);
    }

    const auto& samples = waveform.samples();
    const auto DATA_SIZE =
        static_cast<uint32_t>(samples.size() * sizeof(int16_t));
    const uint32_t FILE_SIZE = 36 + DATA_SIZE;

    // 1. RIFF header
    RiffHeader riff{};
    std::memcpy(riff.chunkId, "RIFF", 4);
    riff.chunkSize = FILE_SIZE;
    std::memcpy(riff.format, "WAVE", 4);

    file.write(reinterpret_cast<const char*>(&riff), sizeof(riff));

    // 2. fmt chunk
    FmtChunk fmt{};
    std::memcpy(fmt.chunkId, "fmt ", 4);
    fmt.chunkSize = 16;
    fmt.audioFormat = 1;  // PCM
    fmt.numChannels = Waveform::NUM_CHANNELS;
    fmt.sampleRate = Waveform::SAMPLE_RATE;
    fmt.byteRate = Waveform::SAMPLE_RATE * Waveform::NUM_CHANNELS *
                   Waveform::BITS_PER_SAMPLE / 8;
    fmt.blockAlign = Waveform::NUM_CHANNELS * Waveform::BITS_PER_SAMPLE / 8;
    fmt.bitsPerSample = Waveform::BITS_PER_SAMPLE;

    file.write(reinterpret_cast<const char*>(&fmt), sizeof(fmt));

    // 3. Data chunk header
    DataChunkHeader dataHeader{};
    std::memcpy(dataHeader.chunkId, "data", 4);
    dataHeader.chunkSize = DATA_SIZE;

    file.write(reinterpret_cast<const char*>(&dataHeader), sizeof(dataHeader));

    // 4. Sample data
    if(!samples.empty())
        file.write(reinterpret_cast<const char*>(samples.data()), DATA_SIZE);

    if(!file)
        throw std::runtime_error("WavWriter: write failed");
}
