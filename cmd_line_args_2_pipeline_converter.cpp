#include "cmd_line_args_2_pipeline_converter.h"
#include <memory>
#include <stdexcept>
#include <utility>

// --- Get a pointer to the function (by filter name)
// which returns a pointer to the filter by its descriptor ---
FilterProducer
CmdLineArgs2PipelineConverter::getFilterProducer(const char* filterName)
{
    auto it = _producers.find(filterName);
    if(it == _producers.end())
        return nullptr;

    return it->second;
}

// --- Just add a Filter producer to a converter ---
void CmdLineArgs2PipelineConverter::addFilterProducer(const char* filterName,
                                                      FilterProducer producer)
{
    if(_producers.find(filterName) != _producers.end())
    {
        throw std::logic_error(std::string("Producer for filter '") +
                               filterName + "' already registered");
    }
    _producers[filterName] = producer;
}

// --- Create a pipeline by the vector of descriptors ---
Pipeline CmdLineArgs2PipelineConverter::createPipeline(
    const std::vector<FilterDescriptor>& descriptors)
{
    Pipeline pipeline;

    for(const auto& descriptor: descriptors)
    {
        FilterProducer producer = getFilterProducer(descriptor.name);
        if(!producer)
        {
            throw std::runtime_error("Unknown filter: " +
                                     std::string(descriptor.name));
        }

        std::unique_ptr<IFilter> filter = producer(descriptor);

        pipeline.addFilter(std::move(filter));
    }

    return pipeline;
}