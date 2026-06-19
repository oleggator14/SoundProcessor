#ifndef NORMALIZE_FILTER_H
#define NORMALIZE_FILTER_H

#include "i_filter.h"

class NormalizeFilter: public IFilter
{
public:
    explicit NormalizeFilter(double peak = 1.0);
    State apply(Waveform* sound) override;

private:
    double _peak;
};

#endif
