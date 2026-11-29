// decomp: module=unk_autoload_0 addr=0x023380b0 name=SND_GetNextInstData
// Iterator over every instrument in a bank, including each entry of drum
// sets and key splits. Returns FALSE once `pos` runs past the last program.

#include "include/snd_bank.h"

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
