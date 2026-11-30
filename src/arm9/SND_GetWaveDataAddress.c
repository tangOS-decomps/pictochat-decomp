// decomp: module=unk_autoload_0 addr=0x023381cc name=SND_GetWaveDataAddress
// Entries below main RAM are offsets into the archive file; anything else is
// an address set by SND_SetWaveDataAddress.

#include "include/snd_bank.h"
#include "include/nitro/snd/snd.h"

#define HW_MAIN_MEM 0x02000000

const void *SND_GetWaveDataAddress(const SNDWaveArc *waveArc, int index)
{
    SNDi_LockMutex();
    u32 offset = waveArc->waveOffset[index];
    const void *address;

    if (offset != 0) {
        if (offset < HW_MAIN_MEM) {
            address = (const u8 *)waveArc + offset;
        } else {
            address = (const void *)offset;
        }
    } else {
        address = NULL;
    }

    SNDi_UnlockMutex();
    return address;
}
