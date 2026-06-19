#include "normalize_filter.h"

#include "../waveform.h"

#include <algorithm>
#include <cstdlib>

NormalizeFilter::NormalizeFilter(double peak): _peak(peak) {}

State NormalizeFilter::apply(Waveform* sound)
{
    if(!sound)
        return State::ERROR;

    auto& samples = sound->samples();
    if(samples.empty())
        return State::OK;

    // 1. Find current peak (max absolute value)
    int currentPeak = 0;
    for(int16_t sample: samples)
    {
        int absValue = std::abs(static_cast<int>(sample));
        if(absValue > currentPeak)
            currentPeak = absValue;
    }

    if(currentPeak == 0)
        return State::OK;

    // 2. Compute scale factor
    const double SCALE = _peak * 32767.0 / currentPeak;

    // 3. Apply scale to each sample with clamping
    for(auto& sample: samples)
    {
        double scaled = static_cast<double>(sample) * SCALE;
        scaled = std::clamp(scaled, -32768.0, 32767.0);
        sample = static_cast<int16_t>(scaled);
    }

    return State::OK;
}
