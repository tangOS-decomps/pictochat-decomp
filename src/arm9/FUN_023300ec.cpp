//cpp
// decomp: module=unk_autoload_0 addr=0x023300ec name=NNSi_SndArcStrmReleaseChannel

// Counts down the timer at +0x128 and fires NNS_SndStrmFreeChannel on the tick that
// reaches zero. `p` is `volatile int *` because the ROM re-reads the field after
// storing it rather than reusing the decremented value.

#pragma thumb on
extern "C" {
extern void NNS_SndStrmFreeChannel(volatile int *);
void NNSi_SndArcStrmReleaseChannel(volatile int *p)
{
    int v = p[0x4a];
    if (v != 0) {
        p[0x4a] = v - 1;
        if (p[0x4a] == 0) NNS_SndStrmFreeChannel(p);
    }
}
}
