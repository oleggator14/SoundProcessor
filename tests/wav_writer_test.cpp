#include <catch2/catch_shim.hpp>

#include <cmath>

#include <cstdio>
#include <fstream>
#include <string>

#include "wav_reader.h"
#include "wav_writer.h"
#include "waveform.h"

namespace {

std::string makeTempPath()
{
    return std::string("/tmp/sound_processor_test.wav");
}

bool fileExists(const std::string& path)
{
    std::ifstream file(path, std::ios::binary);
    return file.good();
}

long fileSize(const std::string& path)
{
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if(!file)
        return -1;
    return static_cast<long>(file.tellg());
}

}  // namespace

TEST_CASE("WavWriter writes waveform that WavReader can read back",
          "[wav_writer]")
{
    std::vector<int16_t> originalSamples = {0,      100,   -100, 32767,
                                            -32768, 12345, -5000};
    Waveform original(originalSamples);

    std::string path = makeTempPath();

    SECTION("round trip preserves samples")
    {
        WavWriter writer;
        writer.write(path.c_str(), original);

        WavReader reader;
        Waveform readBack = reader.read(path.c_str());

        REQUIRE(readBack.size() == original.size());
        REQUIRE(readBack.samples() == original.samples());
    }

    std::remove(path.c_str());
}

TEST_CASE("WavWriter writes empty waveform", "[wav_writer]")
{
    Waveform empty;
    std::string path = makeTempPath();

    WavWriter writer;
    writer.write(path.c_str(), empty);

    // The file must exist and be 44 bytes in size (headers only)
    REQUIRE(fileExists(path));
    REQUIRE(fileSize(path) == 44);

    // And it must be correctly read by our reader
    WavReader reader;
    Waveform readBack = reader.read(path.c_str());
    REQUIRE(readBack.empty());

    std::remove(path.c_str());
}

TEST_CASE("WavWriter throws on invalid path", "[wav_writer]")
{
    Waveform wfm;
    WavWriter writer;
    REQUIRE_THROWS(writer.write("/nonexistent/directory/file.wav", wfm));
}

TEST_CASE("WavWriter and WavReader round-trip a sine-like signal",
          "[wav_writer]")
{
    // Emulate sine wave
    std::vector<int16_t> samples;
    samples.reserve(44100);
    for(size_t i = 0; i < 44100; ++i)
    {
        double time = static_cast<double>(i) / 44100.0;
        double smpl = 20000.0 * std::sin(2.0 * 3.14159265 * 440.0 * time);
        samples.push_back(static_cast<int16_t>(smpl));
    }

    Waveform original(samples);
    std::string path = makeTempPath();

    WavWriter writer;
    writer.write(path.c_str(), original);

    WavReader reader;
    Waveform readBack = reader.read(path.c_str());

    REQUIRE(readBack.size() == original.size());
    REQUIRE(readBack.samples() == original.samples());

    std::remove(path.c_str());
}
