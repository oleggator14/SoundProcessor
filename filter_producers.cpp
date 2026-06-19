// filter_producers.cpp
#include "filter_producers.h"
#include "filters/filters.h"
#include "waveform.h"
#include <cstring>
#include <stdexcept>

namespace FilterProducers {

// --- ampl ---
std::unique_ptr<IFilter> amplCreator(const FilterDescriptor& descriptor)
{
    if(descriptor.params.size() != 1)
        throw std::runtime_error("ampl: expected 1 parameter");

    double factor = 0.0;
    try
    {
        factor = std::stod(descriptor.params[0]);
    }
    catch(const std::exception&)
    {
        throw std::runtime_error("ampl: invalid factor value");
    }

    if(factor < 0)
        throw std::runtime_error("ampl: factor must be >= 0");

    return std::make_unique<AmplFilter>(factor);
}

// --- normalize ---
std::unique_ptr<IFilter> normalizeCreator(const FilterDescriptor& descriptor)
{
    // Parameter is optional
    if(descriptor.params.size() > 1)
        throw std::runtime_error("normalize: expected 0 or 1 parameter");

    double peak = 1.0;  // default
    if(descriptor.params.size() == 1)
    {
        try
        {
            peak = std::stod(descriptor.params[0]);
        }
        catch(const std::exception&)
        {
            throw std::runtime_error("normalize: invalid peak value");
        }

        if(peak < 0.0 || peak > 1.0)
            throw std::runtime_error("normalize: peak must be in range [0, 1]");
    }

    return std::make_unique<NormalizeFilter>(peak);
}

// --- silence ---
std::unique_ptr<IFilter> silenceCreator(const FilterDescriptor& descriptor)
{
    if(descriptor.params.size() != 3)
        throw std::runtime_error(
            "silence: expected 3 parameters (unit start end)");

    const char* unit = descriptor.params[0];
    const bool IS_SEC = std::strcmp(unit, "sec") == 0;
    const bool IS_MS = std::strcmp(unit, "ms") == 0;
    if(!IS_SEC && !IS_MS)
        throw std::runtime_error("silence: unit must be 'sec' or 'ms'");

    double start = 0.0;
    double end = 0.0;
    try
    {
        start = std::stod(descriptor.params[1]);
        end = std::stod(descriptor.params[2]);
    }
    catch(const std::exception&)
    {
        throw std::runtime_error("silence: invalid time values");
    }

    if(start < 0.0)
        throw std::runtime_error("silence: start must be >= 0");
    if(end < start)
        throw std::runtime_error("silence: end must be >= start");

    size_t startSample = IS_SEC ? Waveform::sampleIndexFromSeconds(start)
                                : Waveform::sampleIndexFromMilliseconds(start);
    size_t endSample = IS_SEC ? Waveform::sampleIndexFromSeconds(end)
                              : Waveform::sampleIndexFromMilliseconds(end);

    return std::make_unique<SilenceFilter>(startSample, endSample);
}

// --- timestretch ---
std::unique_ptr<IFilter> timestretchCreator(const FilterDescriptor& descriptor)
{
    if(descriptor.params.size() != 1)
        throw std::runtime_error("timestretch: expected 1 parameter");

    double factor = 0.0;
    try
    {
        factor = std::stod(descriptor.params[0]);
    }
    catch(const std::exception&)
    {
        throw std::runtime_error("timestretch: invalid factor value");
    }

    if(factor <= 0.0)
        throw std::runtime_error("timestretch: factor must be > 0");

    return std::make_unique<TimestretchFilter>(factor);
}

// --- lowpass ---
std::unique_ptr<IFilter> lowpassCreator(const FilterDescriptor& descriptor)
{
    if(descriptor.params.size() != 1)
        throw std::runtime_error("lowpass: expected 1 parameter");

    int windowSize = 0;
    try
    {
        windowSize = std::stoi(descriptor.params[0]);
    }
    catch(const std::exception&)
    {
        throw std::runtime_error("lowpass: invalid window_size value");
    }

    if(windowSize < 1)
        throw std::runtime_error("lowpass: window_size must be >= 1");
    if(windowSize % 2 == 0)
        throw std::runtime_error("lowpass: window_size must be odd");

    return std::make_unique<LowpassFilter>(static_cast<size_t>(windowSize));
}

// --- generator ---
std::unique_ptr<IFilter> generatorCreator(const FilterDescriptor& descriptor)
{
    if(descriptor.params.empty())
        throw std::runtime_error(
            "generator: expected signal type (sin, am, fm)");

    const char* signalType = descriptor.params[0];

    // Helper: parse param at index as double, throw on error.
    auto parseDouble = [&](size_t index, const char* name) -> double
    {
        try
        {
            return std::stod(descriptor.params[index]);
        }
        catch(const std::exception&)
        {
            throw std::runtime_error(
                std::string("generator: invalid value for ") + name);
        }
    };

    if(std::strcmp(signalType, "sin") == 0)
    {
        if(descriptor.params.size() != 3)
            throw std::runtime_error("generator sin: expected 2 parameters "
                                     "(frequency_hz duration_ms)");

        double frequency = parseDouble(1, "frequency_hz");
        double duration = parseDouble(2, "duration_ms");

        if(frequency < 0.0)
            throw std::runtime_error("generator sin: frequency must be >= 0");
        if(duration < 0.0)
            throw std::runtime_error("generator sin: duration must be >= 0");

        return std::make_unique<SinGenFilter>(frequency, duration);
    }

    if(std::strcmp(signalType, "am") == 0)
    {
        if(descriptor.params.size() != 6)
            throw std::runtime_error(
                "generator am: expected 5 parameters "
                "(amplitude carrier_hz modulation_hz depth duration_ms)");

        double amplitude = parseDouble(1, "amplitude");
        double carrier = parseDouble(2, "carrier_hz");
        double modulation = parseDouble(3, "modulation_hz");
        double depth = parseDouble(4, "depth");
        double duration = parseDouble(5, "duration_ms");

        if(amplitude < 0.0 || amplitude > 1.0)
            throw std::runtime_error(
                "generator am: amplitude must be in [0, 1]");
        if(carrier < 0.0)
            throw std::runtime_error("generator am: carrier_hz must be >= 0");
        if(modulation < 0.0)
            throw std::runtime_error(
                "generator am: modulation_hz must be >= 0");
        if(depth < 0.0 || depth > 1.0)
            throw std::runtime_error("generator am: depth must be in [0, 1]");
        if(duration < 0.0)
            throw std::runtime_error("generator am: duration_ms must be >= 0");

        return std::make_unique<AmGenFilter>(amplitude, carrier, modulation,
                                             depth, duration);
    }

    if(std::strcmp(signalType, "fm") == 0)
    {
        if(descriptor.params.size() != 6)
            throw std::runtime_error("generator fm: expected 5 parameters "
                                     "(amplitude carrier_hz modulation_hz "
                                     "deviation_hz duration_ms)");

        double amplitude = parseDouble(1, "amplitude");
        double carrier = parseDouble(2, "carrier_hz");
        double modulation = parseDouble(3, "modulation_hz");
        double deviation = parseDouble(4, "deviation_hz");
        double duration = parseDouble(5, "duration_ms");

        if(amplitude < 0.0 || amplitude > 1.0)
            throw std::runtime_error(
                "generator fm: amplitude must be in [0, 1]");
        if(carrier < 0.0)
            throw std::runtime_error("generator fm: carrier_hz must be >= 0");
        if(modulation <= 0.0)
            throw std::runtime_error("generator fm: modulation_hz must be > 0");
        if(deviation < 0.0)
            throw std::runtime_error("generator fm: deviation_hz must be >= 0");
        if(duration < 0.0)
            throw std::runtime_error("generator fm: duration_ms must be >= 0");

        return std::make_unique<FmGenFilter>(amplitude, carrier, modulation,
                                             deviation, duration);
    }

    throw std::runtime_error(std::string("generator: unknown signal type: ") +
                             signalType);
}

}  // namespace FilterProducers
