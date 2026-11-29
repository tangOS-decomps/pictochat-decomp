//cpp
// decomp: module=unk_autoload_0 addr=0x023301a0 name=FUN_023301a0

// Runs FUN_0233791c(0) when the flag at G_02369d18 is 1, then NNS_SndCaptureStopEffect
// unconditionally.

#pragma thumb on
extern "C" {
extern void FUN_0233791c(int);
extern void NNS_SndCaptureStopEffect(void);
extern int G_02369d18[];
void FUN_023301a0(void)
{
    if (G_02369d18[0] == 1) FUN_0233791c(0);
    NNS_SndCaptureStopEffect();
}
}
