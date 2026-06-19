#ifndef AMPL_FILTER_H
#define AMPL_FILTER_H

#include "i_filter.h"

class AmplFilter: public IFilter
{
public:
    explicit AmplFilter(double factor);
    State apply(Waveform* sound) override;

private:
    double _factor;
};

#endif
