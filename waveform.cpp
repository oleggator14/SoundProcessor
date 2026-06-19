#include "waveform.h"

#include <cmath>
#include <utility>

Waveform::Waveform() = default;

Waveform::Waveform(std::vector<int16_t> samples): _samples(std::move(samples))
{
}

const std::vector<int16_t>& Waveform::samples() const { return _samples; }

std::vector<int16_t>& Waveform::samples() { return _samples; }

void Waveform::setSamples(std::vector<int16_t> samples)
{
    _samples = std::move(samples);
}

size_t Waveform::size() const { return _samples.size(); }

bool Waveform::empty() const { return _samples.empty(); }

void Waveform::resize(size_t newSize, int16_t fill)
{
    _samples.resize(newSize, fill);
}

void Waveform::clear() { _samples.clear(); }

double Waveform::durationSeconds() const
{
    return static_cast<double>(_samples.size()) / SAMPLE_RATE;
}

double Waveform::durationMilliseconds() const
{
    return durationSeconds() * 1000.0;
}

size_t Waveform::sampleIndexFromSeconds(double seconds)
{
    return static_cast<size_t>(std::round(seconds * SAMPLE_RATE));
}

size_t Waveform::sampleIndexFromMilliseconds(double milliseconds)
{
    return sampleIndexFromSeconds(milliseconds / 1000.0);
}
