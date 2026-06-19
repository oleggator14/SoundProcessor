#include "am_gen_filter.h"

#include "../waveform.h"

#include <algorithm>
#include <cmath>
#include <vector>

AmGenFilter::AmGenFilter(double amplitude, double carrierHz,
                         double modulationHz, double depth, double durationMs)
    : _amplitude(amplitude), _carrierHz(carrierHz), _modulationHz(modulationHz),
      _depth(depth), _durationMs(durationMs)
{
}

State AmGenFilter::apply(Waveform* sound)
{
    if(!sound)
        return State::ERROR;

    const size_t NUM_SAMPLES =
        Waveform::sampleIndexFromMilliseconds(_durationMs);
    std::vector<int16_t> samples(NUM_SAMPLES);

    const double TWO_PI_CARRIER = 2.0 * M_PI * _carrierHz;
    const double TWO_PI_MOD = 2.0 * M_PI * _modulationHz;

    for(size_t i = 0; i < NUM_SAMPLES; ++i)
    {
        const double TIME = static_cast<double>(i) / Waveform::SAMPLE_RATE;
        const double ENVELOPE = 1.0 + _depth * std::sin(TWO_PI_MOD * TIME);
        const double CARRIER = std::sin(TWO_PI_CARRIER * TIME);

        double value = _amplitude * 32767.0 * ENVELOPE * CARRIER;
        value = std::clamp(value, -32768.0, 32767.0);
        samples[i] = static_cast<int16_t>(value);
    }

    sound->setSamples(std::move(samples));
    return State::OK;
}
