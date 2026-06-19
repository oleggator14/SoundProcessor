#include <catch2/catch_shim.hpp>

#include <cstdlib>
#include <vector>

#include "filters/ampl_filter.h"
#include "waveform.h"

TEST_CASE("AmplFilter multiplies samples by factor", "[ampl]")
{
    std::vector<int16_t> samples = {100, -200, 50, -50};
    Waveform wfm(samples);

    AmplFilter filter(2.0);
    REQUIRE(filter.apply(&wfm) == State::OK);

    const auto& result = wfm.samples();
    REQUIRE(result[0] == 200);
    REQUIRE(result[1] == -400);
    REQUIRE(result[2] == 100);
    REQUIRE(result[3] == -100);
}

TEST_CASE("AmplFilter with factor 0.5 halves amplitude", "[ampl]")
{
    std::vector<int16_t> samples = {1000, -2000, 500};
    Waveform wfm(samples);

    AmplFilter filter(0.5);
    REQUIRE(filter.apply(&wfm) == State::OK);

    const auto& result = wfm.samples();
    REQUIRE(result[0] == 500);
    REQUIRE(result[1] == -1000);
    REQUIRE(result[2] == 250);
}

TEST_CASE("AmplFilter with factor 1.0 keeps samples unchanged", "[ampl]")
{
    std::vector<int16_t> samples = {123, -456, 789, -1000};
    Waveform wfm(samples);

    AmplFilter filter(1.0);
    REQUIRE(filter.apply(&wfm) == State::OK);
    REQUIRE(wfm.samples() == samples);
}

TEST_CASE("AmplFilter with factor 0 produces silence", "[ampl]")
{
    std::vector<int16_t> samples = {100, -200, 32767, -32768};
    Waveform wfm(samples);

    AmplFilter filter(0.0);
    REQUIRE(filter.apply(&wfm) == State::OK);

    for(int16_t sample: wfm.samples())
        REQUIRE(sample == 0);
}

TEST_CASE("AmplFilter clamps values exceeding int16_t range", "[ampl]")
{
    // 20000 * 3 = 60000 > 32767, must clamp to 32767
    // -20000 * 3 = -60000 < -32768, must clamp to -32768
    std::vector<int16_t> samples = {20000, -20000, 10000, -10000};
    Waveform wfm(samples);

    AmplFilter filter(3.0);
    REQUIRE(filter.apply(&wfm) == State::OK);

    const auto& result = wfm.samples();
    REQUIRE(result[0] == 32767);
    REQUIRE(result[1] == -32768);
    REQUIRE(result[2] == 30000);
    REQUIRE(result[3] == -30000);
}

TEST_CASE("AmplFilter handles empty waveform", "[ampl]")
{
    Waveform wfm;
    AmplFilter filter(2.0);
    REQUIRE(filter.apply(&wfm) == State::OK);
    REQUIRE(wfm.empty());
}

TEST_CASE("AmplFilter handles boundary values without overflow", "[ampl]")
{
    std::vector<int16_t> samples = {32767, -32768};
    Waveform wfm(samples);

    AmplFilter filter(2.0);
    REQUIRE(filter.apply(&wfm) == State::OK);

    const auto& result = wfm.samples();
    REQUIRE(result[0] == 32767);   // clamped
    REQUIRE(result[1] == -32768);  // clamped
}
