#ifndef LOWPASS_FILTER_H
#define LOWPASS_FILTER_H

#include "i_filter.h"

#include <cstddef>

class LowpassFilter: public IFilter
{
public:
    explicit LowpassFilter(size_t windowSize);
    State apply(Waveform* sound) override;

private:
    size_t _windowSize;
};

#endif
