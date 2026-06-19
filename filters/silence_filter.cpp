#include "silence_filter.h"

#include "../waveform.h"

SilenceFilter::SilenceFilter(size_t startSample, size_t endSample)
    : _startSample(startSample), _endSample(endSample)
{
}

State SilenceFilter::apply(Waveform* sound)
{
    if(!sound)
        return State::ERROR;

    if(_endSample < _startSample)
        return State::ERROR;

    auto& samples = sound->samples();
    const size_t SILENCE_LENGTH = _endSample - _startSample + 1;

    // If insertion point is past the end, append silence to the end
    if(_startSample >= samples.size())
    {
        samples.resize(_startSample + SILENCE_LENGTH, 0);
        return State::OK;
    }

    // Insert zeros at the start position, shifting existing samples to the
    // right
    samples.insert(samples.begin() + _startSample, SILENCE_LENGTH, 0);
    return State::OK;
}
