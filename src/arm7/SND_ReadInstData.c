// decomp: module=arm7 addr=0x022c9828 name=SND_ReadInstData
// flags: -O4,s
#include "include/nitro/snd/snd.h"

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
