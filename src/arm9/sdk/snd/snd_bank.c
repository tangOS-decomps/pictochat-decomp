// flags: -O4,p
#include "include/snd_bank.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/snd/snd.h"
#include "include/nns_sndarc.h"

#pragma push
// Unlinks every wave archive the bank uses before the bank is freed.

#pragma thumb on

void SND_DestroyBank(SNDBankData *bank)
{
    SNDWaveArc *waveArc;
    SNDWaveArcLink *prev;
    int i;

    SNDi_LockMutex();

    for (i = 0; i < SND_BANK_TO_WAVEARC_MAX; i++) {
        waveArc = bank->waveArcLink[i].waveArc;
        if (waveArc == NULL) {
            continue;
        }

        if (&bank->waveArcLink[i] == waveArc->topLink) {
            waveArc->topLink = bank->waveArcLink[i].next;
            DC_StoreRange(waveArc, sizeof(SNDWaveArc));
        } else {
            for (prev = waveArc->topLink; prev != NULL; prev = prev->next) {
                if (&bank->waveArcLink[i] == prev->next) {
                    break;
                }
            }
            prev->next = bank->waveArcLink[i].next;
            DC_StoreRange(prev, sizeof(SNDWaveArcLink));
        }
    }

    SNDi_UnlockMutex();
}
#pragma pop

#pragma push
// Detaches every bank link that still points at this archive before it is freed.

#pragma thumb on

void SND_DestroyWaveArc(SNDWaveArc *waveArc)
{
    SNDWaveArcLink *link;

    SNDi_LockMutex();

    link = waveArc->topLink;
    while (link != NULL) {
        SNDWaveArcLink *next = link->next;

        link->waveArc = NULL;
        link->next = NULL;
        DC_StoreRange(link, sizeof(SNDWaveArcLink));
        link = next;
    }

    SNDi_UnlockMutex();
}
#pragma pop

#pragma push
// Start position for walking a bank's instruments with SND_GetNextInstData.

#pragma thumb on

SNDInstPos SND_GetFirstInstDataPos(const SNDBankData *bank)
{
    SNDInstPos pos;

    pos.prgNo = 0;
    pos.index = 0;
    return pos;
}
#pragma pop

#pragma push
// Iterator over every instrument in a bank, including each entry of drum
// sets and key splits. Returns FALSE once `pos` runs past the last program.

#pragma thumb on

BOOL SND_GetNextInstData(const SNDBankData *bank, SNDInstData *inst, SNDInstPos *pos)
{
    while (pos->prgNo < bank->instCount) {
        u32 instOffset = bank->instOffset[pos->prgNo];
        u32 offset;

        inst->type = (u8)instOffset;
        offset = instOffset >> 8;

        switch (inst->type) {
        case SND_INST_PCM:
        case SND_INST_PSG:
        case SND_INST_NOISE:
        case SND_INST_DIRECTPCM:
        case SND_INST_NULL:
            inst->param = *(const SNDInstParam *)((const u8 *)bank + offset);
            pos->prgNo++;
            return TRUE;

        case SND_INST_DRUM_SET: {
            const SNDDrumSet *drumSet = (const SNDDrumSet *)((const u8 *)bank + offset);

            for (; pos->index < (u32)(drumSet->max - drumSet->min + 1); pos->index++) {
                *inst = drumSet->instOffset[pos->index];
                pos->index++;
                return TRUE;
            }
            break;
        }

        case SND_INST_KEY_SPLIT: {
            const SNDKeySplit *keySplit = (const SNDKeySplit *)((const u8 *)bank + offset);

            for (; pos->index < SND_INST_MAX_KEYSPLIT; pos->index++) {
                if (keySplit->key[pos->index] == 0) {
                    break;
                }
                *inst = keySplit->instOffset[pos->index];
                pos->index++;
                return TRUE;
            }
            break;
        }
        }

        pos->prgNo++;
        pos->index = 0;
    }

    return FALSE;
}
#pragma pop

// SND_GetWaveDataCount under its placeholder name.
u32 GetContextField14(const SNDWaveArc *waveArc)
{
    return waveArc->waveCount;
}

#pragma push
#pragma thumb on

void SND_SetWaveDataAddress(SNDWaveArc *waveArc, int index, const void *address)
{
    SNDi_LockMutex();
    waveArc->waveOffset[index] = (u32)address;
    DC_StoreRange(&waveArc->waveOffset[index], sizeof(u32));
    SNDi_UnlockMutex();
}
#pragma pop

// Entries below main RAM are offsets into the archive file; anything else is
// an address set by SND_SetWaveDataAddress.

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
