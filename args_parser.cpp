#include "args_parser.h"

#include <cstring>

namespace {

bool isKnownKey(const char* token)
{
    return std::strcmp(token, "-i") == 0 || std::strcmp(token, "-o") == 0 ||
           std::strcmp(token, "-f") == 0;
}

}  // namespace

ArgsParser::Result ArgsParser::parse(int argc, char* argv[])
{
    if(argc <= 1)
        return Result::NO_ARGS;

    int i = 1;
    while(i < argc)
    {
        const char* token = argv[i];

        if(std::strcmp(token, "-i") == 0)
        {
            if(i + 1 >= argc)
                return Result::BAD_ARGS;
            if(_inFileName != nullptr)
                return Result::BAD_ARGS;  // duplicate -i
            _inFileName = argv[i + 1];
            i += 2;
        }
        else if(std::strcmp(token, "-o") == 0)
        {
            if(i + 1 >= argc)
                return Result::BAD_ARGS;
            if(_outFileName != nullptr)
                return Result::BAD_ARGS;  // duplicate -o
            _outFileName = argv[i + 1];
            i += 2;
        }
        else if(std::strcmp(token, "-f") == 0)
        {
            if(i + 1 >= argc)
                return Result::BAD_ARGS;

            FilterDescriptor descriptor;
            descriptor.name = argv[i + 1];
            i += 2;

            // Collect filter parameters until the next key or end of argv
            while(i < argc && !isKnownKey(argv[i]))
            {
                descriptor.params.push_back(argv[i]);
                ++i;
            }

            _filterDescriptors.push_back(std::move(descriptor));
        }
        else
        {
            return Result::BAD_ARGS;  // unknown token
        }
    }

    return Result::OK;
}
