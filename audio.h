#pragma once
#include <Arduino.h>

// =====================================================================
// audio.h — I2S capture only. Unlike the offline version, there's no
// on-device VAD here: we stream continuously and let Deepgram's own
// "endpointing" detect where each spoken command starts/ends.
// =====================================================================

void audioInit();

// Reads one chunk of audio (blocks briefly, up to ~30ms, waiting for
// DMA data). Fills outBuf (caller-allocated, at least I2S_DMA_BUF_LEN
// int16_t's) with 16-bit PCM samples. Returns the number of samples
// written (0 if nothing was ready).
size_t audioReadChunk(int16_t* outBuf);
