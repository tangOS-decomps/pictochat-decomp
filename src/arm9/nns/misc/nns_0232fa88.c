// flags: -O4,p
#include "include/nns_sndarc.h"
#include "include/nns_snd.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/snd/snd.h"

SNDBankData *NNSi_SndArcLoadBankFile(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr)
{
    SNDBankData *data = NNS_SndArcGetFileAddress(fileId);

    if (data == NULL) {
        data = NNSi_SndArcLoadFile(fileId, NNSi_SndArcBankDisposeCallback, (u32)(bSetAddr ? NNS_SndArcGetCurrent() : NULL), fileId, heap);
        if (bSetAddr && data != NULL)
            NNSi_SndArcSetFileAddress(fileId, data);
    }

    return data;
}

SNDWaveArc *NNSi_SndArcLoadWaveArcFile(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr)
{
    SNDWaveArc *data = NNS_SndArcGetFileAddress(fileId);

    if (data == NULL) {
        data = NNSi_SndArcLoadFile(fileId, NNSi_SndArcWaveArcDisposeCallback, (u32)(bSetAddr ? NNS_SndArcGetCurrent() : NULL), fileId, heap);
        if (bSetAddr && data != NULL)
            NNSi_SndArcSetFileAddress(fileId, data);
    }

    return data;
}

#pragma push
#pragma thumb on

#define WAVEARC_HEADER_SIZE 0x3c    // offsetof(SNDWaveArc, waveOffset)

extern SNDWaveArc G_023bf014;   // header read buffer
// The header read takes the buffer's address from its own pool word, apart from
// the one the waveCount read uses, so it is spelled as a plain address here.
#define waveArcHeaderBuffer ((void *)0x023bf014)

// Loads only the header and offset table of a wave archive whose waves are
// loaded one at a time; the second half of the table records the file
// offsets, the first half is cleared for the wave addresses.
SNDWaveArc *NNSi_SndArcLoadWaveArcTable(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr)
{
    SNDWaveArc *waveArc = (SNDWaveArc *)NNS_SndArcGetFileAddress(fileId);

    if (waveArc == NULL) {
        int tableSize;
        int allocSize;
        NNSSndArc *arc;
        s32 readSize;

        if (NNSi_SndArcReadFile(fileId, waveArcHeaderBuffer, WAVEARC_HEADER_SIZE, 0) != WAVEARC_HEADER_SIZE)
            return NULL;
        tableSize = G_023bf014.waveCount * 4;
        allocSize = tableSize * 2 + WAVEARC_HEADER_SIZE;
        if (heap == 0)
            return NULL;
        arc = bSetAddr ? NNS_SndArcGetCurrent() : NULL;
        waveArc = (SNDWaveArc *)NNS_SndHeapAlloc(heap, allocSize + 0x20, NNSi_SndArcWaveArcTableDisposeCallback, (u32)arc, fileId);
        if (waveArc == NULL)
            return NULL;
        readSize = NNSi_SndArcReadFile(fileId, waveArc, tableSize + WAVEARC_HEADER_SIZE, 0);
        if (readSize != tableSize + WAVEARC_HEADER_SIZE)
            return NULL;
        MI_CpuCopy8(waveArc->waveOffset, &waveArc->waveOffset[waveArc->waveCount], tableSize);
        MI_CpuFill8(waveArc->waveOffset, 0, tableSize);
        DC_StoreRange(waveArc, allocSize);
        if (bSetAddr)
            NNSi_SndArcSetFileAddress(fileId, waveArc);
    }
    return waveArc;
}
#pragma pop

// A heap block holding an archive file is going away: forget its address in
// the archive that loaded it, unless the entry already points elsewhere.
void NNSi_SndArcDisposeFileAddress(void *mem, NNSSndArc *arc, u32 fileId)
{
    if (arc != NULL) {
        u32 enabled = OS_DisableInterrupts();
        NNSSndArc *prev = NNS_SndArcSetCurrent(arc);

        if (mem == NNS_SndArcGetFileAddress(fileId))
            NNSi_SndArcSetFileAddress(fileId, NULL);

        NNS_SndArcSetCurrent(prev);
        OS_RestoreInterrupts(enabled);
    }
}

void NNSi_SndArcBankDisposeCallback(void *mem, u32 size, u32 data1, u32 data2)
{
    NNSi_SndArcDisposeFileAddress(mem, (NNSSndArc *)data1, data2);
    SND_InvalidateBank(mem, (u8 *)mem + size);
    SND_DestroyBank(mem);
}

void NNSi_SndArcWaveArcDisposeCallback(void *mem, u32 size, u32 data1, u32 data2)
{
    NNSi_SndArcDisposeFileAddress(mem, (NNSSndArc *)data1, data2);
    SND_InvalidateWave(mem, (u8 *)mem + size);
    SND_DestroyWaveArc(mem);
}

void NNSi_SndArcWaveArcTableDisposeCallback(void *mem, u32 size, u32 data1, u32 data2)
{
    NNSi_SndArcDisposeFileAddress(mem, (NNSSndArc *)data1, data2);
    SND_DestroyWaveArc(mem);
}

// data1 is the wave archive and data2 the wave index the block was loaded for.
void NNSi_SndArcSingleWaveDisposeCallback(void *mem, u32 size, u32 data1, u32 data2)
{
    if (mem == SND_GetWaveDataAddress((SNDWaveArc *)data1, data2))
        SND_SetWaveDataAddress((SNDWaveArc *)data1, data2, NULL);

    SND_InvalidateWave(mem, (u8 *)mem + size);
}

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

// Loads, one by one, every wave of the archive in bank slot "slot" that one
// of the bank's PCM instruments uses.
BOOL NNSi_SndArcLoadWaves(SNDWaveArc *waveArc, const SNDBankData *bank, int slot, u32 fileId,
                          NNSSndHeapHandle heap)
{
    SNDInstPos pos = SND_GetFirstInstDataPos(bank);
    SNDInstData inst;

    if (bank == NULL)
        return FALSE;

    while (SND_GetNextInstData(bank, &inst, &pos)) {
        if (inst.type == SND_INST_PCM && slot == inst.param.wave[1]) {
            if (!NNSi_SndArcLoadSingleWave(waveArc, inst.param.wave[0], fileId, heap))
                return FALSE;
        }
    }

    return TRUE;
}
