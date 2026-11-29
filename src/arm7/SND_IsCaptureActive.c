// decomp: module=arm7 addr=0x022c7ce4 name=SND_IsCaptureActive
// flags: -O4,s
#include "include/nitro/snd/snd.h"

#pragma thumb on

#define REG_SNDCAPxCNT(cap)     (*(volatile unsigned char *)((cap) + 0x04000508))

int SND_IsCaptureActive(int capture)
{
    return (REG_SNDCAPxCNT(capture) & 0x80) ? 1 : 0;
}
