#ifndef ARGS_PARSER_H
#define ARGS_PARSER_H

#include "filter_descriptor.h"
#include <vector>

class ArgsParser
{
public:
    enum class Result
    {
        OK,
        NO_ARGS,   // show help
        BAD_ARGS,  // incorrect arguments sequence
    };

    ArgsParser() = default;
    Result parse(int argc, char* argv[]);

public:
    const char* getInFileName() const { return _inFileName; }
    const char* getOutFileName() const { return _outFileName; }
    const std::vector<FilterDescriptor>& getFilterDescriptors() const
    {
        return _filterDescriptors;
    }

private:
    const char* _inFileName = nullptr;
    const char* _outFileName = nullptr;
    std::vector<FilterDescriptor> _filterDescriptors;
};

#endif