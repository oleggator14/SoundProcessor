#include "../waveform.h"
#include <catch2/catch_shim.hpp>

TEST_CASE("Waveform default constructor creates empty", "[waveform]")
{
    Waveform wfm;
    REQUIRE(wfm.empty());
    REQUIRE(wfm.size() == 0);
    REQUIRE(wfm.durationSeconds() == 0.0);
}

TEST_CASE("Waveform constructed from vector preserves samples", "[waveform]")
{
    std::vector<int16_t> input = {1, 2, 3, 4, 5};
    Waveform wfm(input);
    REQUIRE(wfm.size() == 5);
    REQUIRE(wfm.samples() == input);
}

TEST_CASE("Waveform duration for one second", "[waveform]")
{
    Waveform wfm(std::vector<int16_t>(Waveform::SAMPLE_RATE, 0));
    REQUIRE(wfm.durationSeconds() == 1.0);
    REQUIRE(wfm.durationMilliseconds() == 1000.0);
}

TEST_CASE("Sample index conversion", "[waveform]")
{
    REQUIRE(Waveform::sampleIndexFromSeconds(1.0) == Waveform::SAMPLE_RATE);
    REQUIRE(Waveform::sampleIndexFromMilliseconds(1000.0) ==
            Waveform::SAMPLE_RATE);
    REQUIRE(Waveform::sampleIndexFromSeconds(0.5) == Waveform::SAMPLE_RATE / 2);
}

TEST_CASE("Resize grows and shrinks samples", "[waveform]")
{
    Waveform wfm;
    wfm.resize(100);
    REQUIRE(wfm.size() == 100);
    REQUIRE(wfm.samples()[0] == 0);  // must be zeros

    wfm.resize(50);
    REQUIRE(wfm.size() == 50);
}

TEST_CASE("setSamples replaces content", "[waveform]")
{
    Waveform wfm;
    wfm.setSamples({10, 20, 30});
    REQUIRE(wfm.size() == 3);
    REQUIRE(wfm.samples()[1] == 20);
}
