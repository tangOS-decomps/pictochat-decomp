// decomp: module=unk_autoload_0 addr=0x0232fbd8 name=FUN_0232fbd8
#pragma thumb on

extern int OS_DisableInterrupts(int a);
extern void OS_RestoreInterrupts(int a);
extern int NNS_SndArcSetCurrent(int a);
extern int NNS_SndArcGetFileAddress(int a);
extern void NNSi_SndArcSetFileAddress(int a, int b);

void FUN_0232fbd8(int a, int b, int c) {
    if (b != 0) {
        int x = OS_DisableInterrupts(a);
        int y = NNS_SndArcSetCurrent(b);
        if (NNS_SndArcGetFileAddress(c) == a) {
            NNSi_SndArcSetFileAddress(c, 0);
        }
        NNS_SndArcSetCurrent(y);
        OS_RestoreInterrupts(x);
    }
}
