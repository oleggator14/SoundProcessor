#include "sin_gen_filter.h"

#include "../waveform.h"

#include <algorithm>
#include <cmath>
#include <vector>

SinGenFilter::SinGenFilter(double frequencyHz, double durationMs)
    : _frequencyHz(frequencyHz), _durationMs(durationMs)
{
}

State SinGenFilter::apply(Waveform* sound)
{
    if(!sound)
        return State::ERROR;

    const size_t NUM_SAMPLES =
        Waveform::sampleIndexFromMilliseconds(_durationMs);

    std::vector<int16_t> samples(NUM_SAMPLES);
    const double TWO_PI_F = 2.0 * M_PI * _frequencyHz;

    for(size_t i = 0; i < NUM_SAMPLES; ++i)
    {
        const double TIME = static_cast<double>(i) / Waveform::SAMPLE_RATE;
        double value = 32767.0 * std::sin(TWO_PI_F * TIME);
        value = std::clamp(value, -32768.0, 32767.0);
        samples[i] = static_cast<int16_t>(value);
    }

    sound->setSamples(std::move(samples));
    return State::OK;
}
