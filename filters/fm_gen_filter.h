#ifndef FM_GEN_FILTER_H
#define FM_GEN_FILTER_H

#include "i_filter.h"

class FmGenFilter: public IFilter
{
public:
    FmGenFilter(double amplitude, double carrierHz, double modulationHz,
                double deviationHz, double durationMs);
    State apply(Waveform* sound) override;

private:
    double _amplitude;
    double _carrierHz;
    double _modulationHz;
    double _deviationHz;
    double _durationMs;
};

#endif
