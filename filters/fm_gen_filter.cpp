#include "fm_gen_filter.h"

#include "../waveform.h"

#include <algorithm>
#include <cmath>
#include <vector>

FmGenFilter::FmGenFilter(double amplitude, double carrierHz,
                         double modulationHz, double deviationHz,
                         double durationMs)
    : _amplitude(amplitude), _carrierHz(carrierHz), _modulationHz(modulationHz),
      _deviationHz(deviationHz), _durationMs(durationMs)
{
}

State FmGenFilter::apply(Waveform* sound)
{
    if(!sound)
        return State::ERROR;
    if(_modulationHz <= 0.0)
        return State::ERROR;

    const size_t NUM_SAMPLES =
        Waveform::sampleIndexFromMilliseconds(_durationMs);
    std::vector<int16_t> samples(NUM_SAMPLES);

    const double TWO_PI_CARRIER = 2.0 * M_PI * _carrierHz;
    const double TWO_PI_MOD = 2.0 * M_PI * _modulationHz;
    const double DEV_RATIO = _deviationHz / _modulationHz;

    for(size_t i = 0; i < NUM_SAMPLES; ++i)
    {
        const double TIME = static_cast<double>(i) / Waveform::SAMPLE_RATE;
        const double PHASE =
            TWO_PI_CARRIER * TIME + DEV_RATIO * std::sin(TWO_PI_MOD * TIME);

        double value = _amplitude * 32767.0 * std::sin(PHASE);
        value = std::clamp(value, -32768.0, 32767.0);
        samples[i] = static_cast<int16_t>(value);
    }

    sound->setSamples(std::move(samples));
    return State::OK;
}
