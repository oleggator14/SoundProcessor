#ifndef WAV_WRITER_H
#define WAV_WRITER_H

class Waveform;

class WavWriter
{
public:
    void write(const char* path, const Waveform& waveform);
};

#endif
