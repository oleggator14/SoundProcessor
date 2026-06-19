#ifndef WAVEFORM_H
#define WAVEFORM_H

#include <cstddef>
#include <cstdint>
#include <vector>

class Waveform
{
public:
    static constexpr uint32_t SAMPLE_RATE = 44100;
    static constexpr uint16_t NUM_CHANNELS = 1;
    static constexpr uint16_t BITS_PER_SAMPLE = 16;

    Waveform();
    explicit Waveform(std::vector<int16_t> samples);

    // Access to samples
    const std::vector<int16_t>& samples() const;
    std::vector<int16_t>& samples();
    void setSamples(std::vector<int16_t> samples);

    // Size
    size_t size() const;
    bool empty() const;
    void resize(size_t newSize, int16_t fill = 0);
    void clear();

    // Time
    double durationSeconds() const;
    double durationMilliseconds() const;
    static size_t sampleIndexFromSeconds(double seconds);
    static size_t sampleIndexFromMilliseconds(double milliseconds);

private:
    std::vector<int16_t> _samples;
};

#endif
