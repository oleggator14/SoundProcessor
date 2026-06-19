#include "application.h"
#include "args_parser.h"
#include "cmd_line_args_2_pipeline_converter.h"
#include "filter_producers.h"
#include "pipeline.h"
#include "wav_reader.h"
#include "wav_writer.h"
#include <iostream>

void Application::printHelp() const
{
    std::cout << "Usage: sound_processor [-i input.wav] [-o output.wav] "
                 "[-f filter_name [params...]] ...\n";
    std::cout << "\n";
    std::cout << "Transforming filters:\n";
    std::cout << "  ampl factor                                     "
                 "— multiply each sample by factor (factor >= 0)\n";
    std::cout << "  normalize [peak]                                "
                 "— normalize peak amplitude (0 <= peak <= 1, default 1)\n";
    std::cout << "  silence unit start end                          "
                 "— insert silence (unit: sec|ms)\n";
    std::cout << "  timestretch factor                              "
                 "— stretch/compress signal in time (factor > 0)\n";
    std::cout << "  lowpass window_size                             "
                 "— moving average smoothing (odd window_size >= 1)\n";
    std::cout << "\n";
    std::cout << "Generators (ignore input signal):\n";
    std::cout << "  generator sin frequency_hz duration_ms          "
                 "— sine wave\n";
    std::cout << "  generator am amplitude carrier_hz modulation_hz depth "
                 "duration_ms  — amplitude-modulated signal\n";
    std::cout << "  generator fm amplitude carrier_hz modulation_hz "
                 "deviation_hz duration_ms  — frequency-modulated signal\n";
}

// --- Declare and add available filters ---
void Application::configure()
{
    _converter.addFilterProducer("ampl", FilterProducers::amplCreator);
    _converter.addFilterProducer("normalize",
                                 FilterProducers::normalizeCreator);
    _converter.addFilterProducer("silence", FilterProducers::silenceCreator);
    _converter.addFilterProducer("timestretch",
                                 FilterProducers::timestretchCreator);
    _converter.addFilterProducer("lowpass", FilterProducers::lowpassCreator);
    _converter.addFilterProducer("generator",
                                 FilterProducers::generatorCreator);
}

int Application::start(int argc, char* argv[])
{
    ArgsParser parser;
    ArgsParser::Result res = parser.parse(argc, argv);
    if(res == ArgsParser::Result::NO_ARGS)
    {
        printHelp();
        return 0;
    }
    else if(res == ArgsParser::Result::BAD_ARGS)
    {
        return 1;
    }

    Pipeline pipeline =
        _converter.createPipeline(parser.getFilterDescriptors());

    Waveform waveform;
    if(parser.getInFileName())
    {
        WavReader reader;
        waveform = reader.read(parser.getInFileName());
    }

    pipeline.apply(&waveform);

    if(parser.getOutFileName())
    {
        WavWriter writer;
        writer.write(parser.getOutFileName(), waveform);
    }

    return 0;
}
