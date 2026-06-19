#ifndef FILTER_DESCRIPTOR_H
#define FILTER_DESCRIPTOR_H

#include <vector>

struct FilterDescriptor
{
    const char* name;                 // filter name
    std::vector<const char*> params;  // parameters
};

#endif