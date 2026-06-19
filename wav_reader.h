#ifndef WAV_READER_H
#define WAV_READER_H

#include "waveform.h"

class WavReader
{
public:
    Waveform read(const char* path);
};

#endif
