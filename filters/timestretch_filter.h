#ifndef TIMESTRETCH_FILTER_H
#define TIMESTRETCH_FILTER_H

#include "i_filter.h"

class TimestretchFilter: public IFilter
{
public:
    explicit TimestretchFilter(double factor);
    State apply(Waveform* sound) override;

private:
    double _factor;
};

#endif
