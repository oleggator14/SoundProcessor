#ifndef SIN_GEN_FILTER_H
#define SIN_GEN_FILTER_H

#include "i_filter.h"

class SinGenFilter: public IFilter
{
public:
    SinGenFilter(double frequencyHz, double durationMs);
    State apply(Waveform* sound) override;

private:
    double _frequencyHz;
    double _durationMs;
};

#endif
