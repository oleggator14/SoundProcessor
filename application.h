#ifndef APPLICATION_H
#define APPLICATION_H

#include "cmd_line_args_2_pipeline_converter.h"

class Application
{
public:
    void configure();
    int start(int argc, char* argv[]);

private:
    void printHelp() const;
    CmdLineArgs2PipelineConverter _converter;
};

#endif