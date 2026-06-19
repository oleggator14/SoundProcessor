#include "lowpass_filter.h"

#include "../waveform.h"

#include <vector>

LowpassFilter::LowpassFilter(size_t windowSize): _windowSize(windowSize) {}

State LowpassFilter::apply(Waveform* sound)
{
    if(!sound)
        return State::ERROR;
    if(_windowSize < 1 || _windowSize % 2 == 0)
        return State::ERROR;

    const auto& oldSamples = sound->samples();
    if(oldSamples.empty())
        return State::OK;

    const size_t SIZE = oldSamples.size();
    const long HALF = static_cast<long>(_windowSize / 2);
    std::vector<int16_t> newSamples(SIZE);

    for(size_t i = 0; i < SIZE; ++i)
    {
        long sum = 0;
        for(long offset = -HALF; offset <= HALF; ++offset)
        {
            long idx = static_cast<long>(i) + offset;
            // Clamp index to signal boundaries (replicate edges).
            if(idx < 0)
                idx = 0;
            else if(idx >= static_cast<long>(SIZE))
                idx = static_cast<long>(SIZE) - 1;
            sum += oldSamples[idx];
        }
        newSamples[i] =
            static_cast<int16_t>(sum / static_cast<long>(_windowSize));
    }

    sound->setSamples(std::move(newSamples));
    return State::OK;
}
