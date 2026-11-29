// decomp: module=unk_autoload_0 addr=0x0232fb10 name=NNSi_SndArcLoadWaveArcTable
#pragma thumb on
#include "include/nns_sndarc.h"
#include "include/nns_snd.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"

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
