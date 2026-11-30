// decomp: module=unk_autoload_0 addr=0x0232fc94 name=NNSi_SndArcLoadSingleWave
#include "include/nns_sndarc.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/snd/snd.h"

BOOL NNSi_SndArcLoadSingleWave(SNDWaveArc *waveArc, u32 index, u32 fileId, NNSSndHeapHandle heap)
{
    u32 waveCount;
    const SNDWaveArc *shifted;
    u32 offset;
    u32 size;
    void *wave;

    if (SND_GetWaveDataAddress(waveArc, index) != NULL)
        return TRUE;

    waveCount = GetContextField14(waveArc);
    // The file offsets sit waveCount words past waveOffset (see the wave
    // archive table loader), so read them through a view shifted that far.
    shifted = (const SNDWaveArc *)((const u32 *)waveArc + (waveArc->waveCount + index));
    offset = shifted->waveOffset[0];
    size = (index < waveCount - 1 ? shifted->waveOffset[1] : waveArc->fileHeader.fileSize) - offset;

    if (heap == NULL)
        return FALSE;

    wave = NNS_SndHeapAlloc(heap, size + 32, NNSi_SndArcSingleWaveDisposeCallback, (u32)waveArc, index);
    if (wave == NULL)
        return FALSE;

    if (NNSi_SndArcReadFile(fileId, wave, size, offset) != size)
        return FALSE;

    DC_StoreRange(wave, size);
    SND_SetWaveDataAddress(waveArc, index, wave);
    return TRUE;
}
