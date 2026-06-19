#ifndef I_FILTER_H
#define I_FILTER_H

class Waveform;

enum class State
{
    OK,
    ERROR,
};

class IFilter
{
public:
    virtual ~IFilter() = default;
    virtual State apply(Waveform* sound) = 0;
};

#endif
