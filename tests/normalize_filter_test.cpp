#include <catch2/catch_shim.hpp>

#include "filters/normalize_filter.h"
#include "waveform.h"

TEST_CASE("NormalizeFilter brings peak to maximum (peak = 1.0)", "[normalize]")
{
    std::vector<int16_t> samples = {100, -200, 50, -150};
    Waveform wfm(samples);

    NormalizeFilter filter(1.0);
    REQUIRE(filter.apply(&wfm) == State::OK);

    const auto& result = wfm.samples();
    // Maximum absolute value should now be close to 32767.
    int16_t maxAbs = 0;
    for(int16_t sample: result)
    {
        int absValue = std::abs(static_cast<int>(sample));
        if(absValue > maxAbs)
            maxAbs = static_cast<int16_t>(absValue);
    }
    REQUIRE(maxAbs == 32767);
}

TEST_CASE("NormalizeFilter scales to fraction of max (peak = 0.5)",
          "[normalize]")
{
    std::vector<int16_t> samples = {100, -200};
    Waveform wfm(samples);

    NormalizeFilter filter(0.5);
    REQUIRE(filter.apply(&wfm) == State::OK);

    const auto& result = wfm.samples();
    // Original peak was 200. After scaling with peak=0.5,
    // max abs value should be ~0.5 * 32767 = 16383 or 16384.
    int maxAbs = 0;
    for(int16_t sample: result)
    {
        int absValue = std::abs(static_cast<int>(sample));
        if(absValue > maxAbs)
            maxAbs = absValue;
    }
    REQUIRE(maxAbs >= 16383);
    REQUIRE(maxAbs <= 16384);
}

TEST_CASE("NormalizeFilter handles empty waveform", "[normalize]")
{
    Waveform wfm;
    NormalizeFilter filter;
    REQUIRE(filter.apply(&wfm) == State::OK);
    REQUIRE(wfm.empty());
}

TEST_CASE("NormalizeFilter handles zero signal", "[normalize]")
{
    std::vector<int16_t> samples = {0, 0, 0, 0};
    Waveform wfm(samples);

    NormalizeFilter filter;
    REQUIRE(filter.apply(&wfm) == State::OK);

    // Should remain unchanged
    for(int16_t sample: wfm.samples())
        REQUIRE(sample == 0);
}

TEST_CASE("NormalizeFilter preserves signal shape", "[normalize]")
{
    // Signal pattern: 100, -100, 50, -50
    // Ratios between samples should be preserved after normalization.
    std::vector<int16_t> samples = {100, -100, 50, -50};
    Waveform wfm(samples);

    NormalizeFilter filter(1.0);
    REQUIRE(filter.apply(&wfm) == State::OK);

    const auto& result = wfm.samples();
    // s[0] and s[1] should be opposite and equal in magnitude
    REQUIRE(result[0] == -result[1]);
    // s[2] should be roughly half of s[0]
    REQUIRE(std::abs(result[2]) >= std::abs(result[0]) / 2 - 1);
    REQUIRE(std::abs(result[2]) <= std::abs(result[0]) / 2 + 1);
}
