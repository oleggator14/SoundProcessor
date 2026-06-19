#include "timestretch_filter.h"

#include "../waveform.h"

#include <cmath>
#include <vector>

TimestretchFilter::TimestretchFilter(double factor): _factor(factor) {}

State TimestretchFilter::apply(Waveform* sound)
{
    if(!sound)
        return State::ERROR;
    if(_factor <= 0.0)
        return State::ERROR;

    const auto& oldSamples = sound->samples();
    if(oldSamples.empty())
        return State::OK;

    const size_t OLD_SIZE = oldSamples.size();
    const auto NEW_SIZE = static_cast<size_t>(
        std::round(static_cast<double>(OLD_SIZE) * _factor));

    std::vector<int16_t> newSamples(NEW_SIZE);

    for(size_t i = 0; i < NEW_SIZE; ++i)
    {
        const double POS = static_cast<double>(i) / _factor;
        const auto INT_PART = static_cast<size_t>(POS);
        const double FRAC = POS - static_cast<double>(INT_PART);

        double value;
        if(INT_PART + 1 < OLD_SIZE)
        {
            value = static_cast<double>(oldSamples[INT_PART]) * (1.0 - FRAC) +
                    static_cast<double>(oldSamples[INT_PART + 1]) * FRAC;
        }
        else
        {
            // Last sample has no right neighbor — use it directly.
            value = static_cast<double>(
                oldSamples[INT_PART < OLD_SIZE ? INT_PART : OLD_SIZE - 1]);
        }

        newSamples[i] = static_cast<int16_t>(value);
    }

    sound->setSamples(std::move(newSamples));
    return State::OK;
}
