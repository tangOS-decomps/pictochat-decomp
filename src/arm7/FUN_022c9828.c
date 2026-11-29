// decomp: module=arm7 addr=0x022c9828 name=FUN_022c9828
// flags: -O4,s
#pragma thumb on

typedef struct SNDInstParam {
    unsigned short wave[2];
    unsigned char originalKey;
    unsigned char attack;
    unsigned char decay;
    unsigned char sustain;
    unsigned char release;
    unsigned char pan;
} SNDInstParam;

typedef struct SNDInstData {
    unsigned char type;
    unsigned char padding;
    SNDInstParam param;
} SNDInstData;

typedef struct SNDDrumSet {
    unsigned char min;
    unsigned char max;
    SNDInstData instOffset[1];
} SNDDrumSet;

typedef struct SNDKeySplit {
    unsigned char key[8];
    SNDInstData instOffset[1];
} SNDKeySplit;

typedef struct SNDBankData {
    unsigned char header[0x38];
    unsigned int instCount;
    unsigned int instOffset[1];
} SNDBankData;

enum {
    SND_INST_INVALID = 0,
    SND_INST_PCM = 1,
    SND_INST_PSG = 2,
    SND_INST_NOISE = 3,
    SND_INST_DIRECTPCM = 4,
    SND_INST_NULL = 5,
    SND_INST_DRUM_SET = 16,
    SND_INST_KEY_SPLIT = 17
};

extern void FUN_022c7bc4(void);
extern void FUN_022c7bc8(void);

int FUN_022c9828(const SNDBankData *bank, int prgNo, int key, SNDInstData *inst)
{
    unsigned int off;

    if (prgNo < 0) {
        return 0;
    }

    FUN_022c7bc4();
    if (prgNo >= bank->instCount) {
        FUN_022c7bc8();
        return 0;
    }

    off = bank->instOffset[prgNo];
    inst->type = (unsigned char)off;
    off >>= 8;

    switch (inst->type) {
    case SND_INST_PCM:
    case SND_INST_PSG:
    case SND_INST_NOISE:
    case SND_INST_DIRECTPCM:
    case SND_INST_NULL:
        inst->param = *(const SNDInstParam *)((const unsigned char *)bank + off);
        break;

    case SND_INST_DRUM_SET: {
        const SNDDrumSet *drumSet = (const SNDDrumSet *)((const unsigned char *)bank + off);
        int max = drumSet->max;
        int min = drumSet->min;

        if (key < min || key > max) {
            FUN_022c7bc8();
            return 0;
        }
        *inst = drumSet->instOffset[key - min];
        break;
    }

    case SND_INST_KEY_SPLIT: {
        int index = 0;
        const SNDKeySplit *keySplit = (const SNDKeySplit *)((const unsigned char *)bank + off);

        while (key > keySplit->key[index]) {
            index++;
            if (index >= 8) {
                FUN_022c7bc8();
                return 0;
            }
        }
        *inst = keySplit->instOffset[index];
        break;
    }

    case SND_INST_INVALID:
    default:
        FUN_022c7bc8();
        return 0;
    }

    FUN_022c7bc8();
    return 1;
}
