// decomp: module=unk_autoload_0 addr=0x023381ac name=SND_SetWaveDataAddress

#include "include/snd_bank.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/snd/snd.h"

#pragma thumb on

void SND_SetWaveDataAddress(SNDWaveArc *waveArc, int index, const void *address)
{
    SNDi_LockMutex();
    waveArc->waveOffset[index] = (u32)address;
    DC_StoreRange(&waveArc->waveOffset[index], sizeof(u32));
    SNDi_UnlockMutex();
}

