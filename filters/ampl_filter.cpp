// filters/ampl_filter.cpp
#include "ampl_filter.h"
#include "../waveform.h"
#include <algorithm>

AmplFilter::AmplFilter(double factor): _factor(factor) {}

State AmplFilter::apply(Waveform* sound)
{
    if(!sound)
        return State::ERROR;

    auto& samples = sound->samples();
    for(auto& sample: samples)
    {
        double scaledSample = static_cast<double>(sample) * _factor;
        scaledSample = std::clamp(scaledSample, -32768.0, 32767.0);
        sample = static_cast<int16_t>(scaledSample);
    }
    return State::OK;
}
