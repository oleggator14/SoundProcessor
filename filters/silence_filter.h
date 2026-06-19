#ifndef SILENCE_FILTER_H
#define SILENCE_FILTER_H

#include "i_filter.h"

#include <cstddef>

class SilenceFilter: public IFilter
{
public:
    SilenceFilter(size_t startSample, size_t endSample);
    State apply(Waveform* sound) override;

private:
    size_t _startSample;
    size_t _endSample;
};

#endif
