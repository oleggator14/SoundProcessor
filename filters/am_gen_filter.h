#ifndef AM_GEN_FILTER_H
#define AM_GEN_FILTER_H

#include "i_filter.h"

class AmGenFilter: public IFilter
{
public:
    AmGenFilter(double amplitude, double carrierHz, double modulationHz,
                double depth, double durationMs);
    State apply(Waveform* sound) override;

private:
    double _amplitude;
    double _carrierHz;
    double _modulationHz;
    double _depth;
    double _durationMs;
};

#endif
