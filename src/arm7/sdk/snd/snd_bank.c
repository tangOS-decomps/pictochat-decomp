// flags: -O4,s
#include "include/nitro/snd/snd.h"

#pragma push
#pragma thumb on

BOOL SND_ReadInstData(const SNDBankData *bank, int prgNo, int key, SNDInstData *inst)
{
    u32 off;

    if (prgNo < 0) {
        return FALSE;
    }

    SNDi_LockMutex();
    if (prgNo >= bank->instCount) {
        SNDi_UnlockMutex();
        return FALSE;
    }

    off = bank->instOffset[prgNo];
    inst->type = (u8)off;
    off >>= 8;

    switch (inst->type) {
    case SND_INST_PCM:
    case SND_INST_PSG:
    case SND_INST_NOISE:
    case SND_INST_DIRECTPCM:
    case SND_INST_NULL:
        inst->param = *(const SNDInstParam *)((const u8 *)bank + off);
        break;

    case SND_INST_DRUM_SET: {
        const SNDDrumSet *drumSet = (const SNDDrumSet *)((const u8 *)bank + off);
        int max = drumSet->max;
        int min = drumSet->min;

        if (key < min || key > max) {
            SNDi_UnlockMutex();
            return FALSE;
        }
        *inst = drumSet->instOffset[key - min];
        break;
    }

    case SND_INST_KEY_SPLIT: {
        int index = 0;
        const SNDKeySplit *keySplit = (const SNDKeySplit *)((const u8 *)bank + off);

        while (key > keySplit->key[index]) {
            index++;
            if (index >= SND_INST_MAX_KEYSPLIT) {
                SNDi_UnlockMutex();
                return FALSE;
            }
        }
        *inst = keySplit->instOffset[index];
        break;
    }

    case SND_INST_INVALID:
    default:
        SNDi_UnlockMutex();
        return FALSE;
    }

    SNDi_UnlockMutex();
    return TRUE;
}
#pragma pop

// Entries below main RAM (0x02000000) are offsets into the archive file;
// anything else is an address the ARM9 set with SND_SetWaveDataAddress.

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

#pragma push
//
// Starts one note of an instrument on an allocated channel: the instrument
// type picks how the channel is started (a wave from the bank's wave archive,
// a wave at a fixed address, a PSG square wave or noise), and only if that
// succeeds are the key, velocity, envelope and pan copied across. A release
// of 0xff means "no release": the note then plays until stopped.
// Verify with size 0xdc, not 0xd2 - the stated size stops inside the epilogue.

#pragma thumb on

BOOL SND_NoteOn(SNDExChannel *chp, int key, int velocity, s32 length, const SNDBankData *bank,
                const SNDInstData *inst)
{
    const SNDWaveData *waveData;
    u32 index;
    u32 slot;
    BOOL ok;
    const SNDWaveArc *waveArc;
    u8 release = inst->param.release;

    if (release == 0xff) {
        length = -1;
        release = 0;
    }

    switch (inst->type) {
    case SND_INST_PCM:
    case SND_INST_DIRECTPCM:
        if (inst->type == SND_INST_PCM) {
            // Reading wave[0] before the archive lookup is load-bearing: it
            // reserves r1 for `index` so the lookup's temporaries land in r0/r2.
            index = inst->param.wave[0];
            slot = inst->param.wave[1];
            waveArc = bank->waveArcLink[slot].waveArc;
            if (waveArc == NULL) {
                waveData = NULL;
            } else if (index >= waveArc->waveCount) {
                waveData = NULL;
            } else {
                waveData = SND_GetWaveDataAddress(waveArc, index);
            }
        } else {
            waveData = (const SNDWaveData *)(((u32)inst->param.wave[1] << 16) | inst->param.wave[0]);
        }
        if (waveData != NULL) {
            ok = SND_StartExChannelPcm(chp, &waveData->param, waveData->samples, length);
        } else {
            ok = FALSE;
        }
        break;
    case SND_INST_PSG:
        ok = SND_StartExChannelPsg(chp, inst->param.wave[0], length);
        break;
    case SND_INST_NOISE:
        ok = SND_StartExChannelNoise(chp, length);
        break;
    default:
        ok = FALSE;
        break;
    }

    if (!ok) {
        return FALSE;
    }

    chp->key = (u8)key;
    chp->originalKey = inst->param.originalKey;
    chp->velocity = (u8)velocity;
    SND_SetExChannelAttack(chp, inst->param.attack);
    SND_SetExChannelDecay(chp, inst->param.decay);
    SND_SetExChannelSustain(chp, inst->param.sustain);
    SND_SetExChannelRelease(chp, release);
    chp->initPan = inst->param.pan - 0x40;
    return TRUE;
}
#pragma pop
