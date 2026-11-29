//cpp
// decomp: module=unk_autoload_0 addr=0x0232fb10 name=FUN_0232fb10
// verify: python tools/match.py --c src/arm9/FUN_0232fb10.cpp --func FUN_0232fb10 --addr 0x0232fb10 --size 0xc8 --module unk_autoload_0 --version 2.0/sp1

extern "C" {
int NNS_SndArcGetFileAddress(int);
int NNSi_SndArcReadFile(int, void *, int, int);
void *NNS_SndArcGetCurrent(void);
int NNS_SndHeapAlloc(int, int, void *, void *, int);
void FUN_02337584(void *, void *, int);
void FUN_023374f0(void *, int, int);
void DC_StoreRange(void *, int);
void NNSi_SndArcSetFileAddress(int, int);

struct Global_023bf014 {
    char pad00[0x38];
    int count;
};

extern Global_023bf014 G_023bf014;

int FUN_0232fb10(int input, int owner, int notify)
{
    int result = NNS_SndArcGetFileAddress(input);
    if (result == 0) {
        int n4;
        int n8;
        void *context;

        if (NNSi_SndArcReadFile(input, (void *)0x023bf014, 0x3c, 0) != 0x3c) {
            return 0;
        }
        n4 = G_023bf014.count * 4;
        n8 = n4 * 2 + 0x3c;
        if (owner == 0) {
            return 0;
        }
        context = notify ? NNS_SndArcGetCurrent() : 0;
        result = NNS_SndHeapAlloc(owner, n8 + 0x20, (void *)0x0232fc55, context, input);
        if (result == 0) {
            return 0;
        }
        int copied = NNSi_SndArcReadFile(input, (void *)result, n4 + 0x3c, 0);
        if (copied != n4 + 0x3c) {
            return 0;
        }
        FUN_02337584((void *)(result + 0x3c),
                     (void *)(result + 0x3c + *(int *)(result + 0x38) * 4), n4);
        FUN_023374f0((void *)(result + 0x3c), 0, n4);
        DC_StoreRange((void *)result, n8);
        if (notify) {
            NNSi_SndArcSetFileAddress(input, result);
        }
    }
    return result;
}
}
