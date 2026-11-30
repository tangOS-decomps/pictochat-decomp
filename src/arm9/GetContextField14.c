#include "include/nns_sndarc.h"

// SND_GetWaveDataCount under its placeholder name.
u32 GetContextField14(const SNDWaveArc *waveArc)
{
    return waveArc->waveCount;
}
