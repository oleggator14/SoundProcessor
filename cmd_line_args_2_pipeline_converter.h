#ifndef CMD_LINE_ARGS_2_PIPELINE_CONVERTER_H
#define CMD_LINE_ARGS_2_PIPELINE_CONVERTER_H

#include "filter_descriptor.h"
#include "filters/i_filter.h"
#include "pipeline.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

using FilterProducer = std::unique_ptr<IFilter> (*)(const FilterDescriptor&);

class CmdLineArgs2PipelineConverter
{
public:
    Pipeline createPipeline(const std::vector<FilterDescriptor>& descriptors);

public:
    void addFilterProducer(const char* filterName, FilterProducer producer);
    FilterProducer getFilterProducer(const char* filterName);

private:
    std::map<std::string, FilterProducer> _producers;
};

#endif