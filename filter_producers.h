#ifndef FILTER_PRODUCERS_H
#define FILTER_PRODUCERS_H

#include "filter_descriptor.h"
#include "filters/i_filter.h"
#include <memory>

namespace FilterProducers {
std::unique_ptr<IFilter> amplCreator(const FilterDescriptor& desc);
std::unique_ptr<IFilter> normalizeCreator(const FilterDescriptor& descriptor);
std::unique_ptr<IFilter> silenceCreator(const FilterDescriptor& descriptor);
std::unique_ptr<IFilter> timestretchCreator(const FilterDescriptor& descriptor);
std::unique_ptr<IFilter> lowpassCreator(const FilterDescriptor& descriptor);
std::unique_ptr<IFilter> generatorCreator(const FilterDescriptor& descriptor);
}  // namespace FilterProducers

#endif
