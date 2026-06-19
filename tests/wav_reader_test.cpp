#include <catch2/catch_shim.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>

#include "wav_reader.h"
#include "waveform.h"

namespace {
constexpr const char* SINE_PATH =
    PROJECT_SOURCE_DIR "/tests/data/sine_440hz.wav";
}

TEST_CASE("WavReader reads sine wave file: basic properties", "[wav_reader]")
{
    WavReader reader;
    Waveform wfm = reader.read(SINE_PATH);

    SECTION("number of samples equals one second of audio")
    {
        REQUIRE(wfm.size() == Waveform::SAMPLE_RATE);
    }

    SECTION("duration is one second") { REQUIRE(wfm.durationSeconds() == 1.0); }

    SECTION("waveform is not empty") { REQUIRE_FALSE(wfm.empty()); }
}

TEST_CASE("WavReader sine wave content checks", "[wav_reader]")
{
    WavReader reader;
    Waveform wfm = reader.read(SINE_PATH);
    const auto& samples = wfm.samples();

    SECTION("first sample is zero (sine starts at phase 0)")
    {
        REQUIRE(std::abs(samples[0]) < 100);
    }

    SECTION("samples cover wide amplitude range")
    {
        int16_t minVal = *std::min_element(samples.begin(), samples.end());
        int16_t maxVal = *std::max_element(samples.begin(), samples.end());

        // The sine wave should reach significant amplitudes in both directions.
        // By default, sox (sox -n -r 44100 -b 16 -c 1 tests/data/sine_440hz.wav
        // synth 1 sine 440) generates with an amplitude of approximately 0.9 of
        // the maximum.
        REQUIRE(maxVal > 20000);
        REQUIRE(minVal < -20000);
    }

    SECTION("signal crosses zero ~880 times in 1 second (440 Hz × 2 crossings "
            "per cycle)")
    {
        int zeroCrossings = 0;
        for(size_t i = 1; i < samples.size(); ++i)
        {
            // The signs are different → there was a transition through 0
            // between them
            if((samples[i - 1] < 0 && samples[i] >= 0) ||
               (samples[i - 1] >= 0 && samples[i] < 0))
            {
                ++zeroCrossings;
            }
        }
        // We allow an error of ±2 for extreme effects
        REQUIRE(zeroCrossings >= 878);
        REQUIRE(zeroCrossings <= 882);
    }
}

TEST_CASE("WavReader throws on non-existent file", "[wav_reader]")
{
    WavReader reader;
    REQUIRE_THROWS(reader.read("nonexistent.wav"));
}
