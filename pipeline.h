#ifndef PIPELINE_H
#define PIPELINE_H

#include "filters/i_filter.h"
#include "waveform.h"
#include <cstddef>
#include <memory>
#include <vector>

class Pipeline
{
public:
    State apply(Waveform* sound);

public:
    void addFilter(std::unique_ptr<IFilter> filter);
    size_t filterCount() const;
    const IFilter* operator[](size_t ind) const;

private:
    std::vector<std::unique_ptr<IFilter>> _filters;
};

#endif
