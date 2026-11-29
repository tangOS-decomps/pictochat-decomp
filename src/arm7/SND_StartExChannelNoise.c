// decomp: module=arm7 addr=0x022c81a8 name=SND_StartExChannelNoise
// flags: -O4,s
#include "include/nitro/snd/snd.h"

// Same shape as SND_StartExChannelPsg but for the two opcodes 0xe..0xf: marks the
// request block kind 2, sets the 0x1f46 timeout at +0x3c and forwards it to
// 0x022c864c.  No user word is stored.  Out-of-range opcodes give 0.

#pragma thumb on

extern void SndEx_StartChannel(void *req, int arg);

int SND_StartExChannelNoise(void *req, int arg)
{
    unsigned char *p = (unsigned char *)req;
    unsigned char op = p[0];
    if (op < 0xe) return 0;
    if (op > 0xf) return 0;
    p[1] = 2;
    *(unsigned short *)(p + 0x3c) = 0x1f46;
    SndEx_StartChannel(req, arg);
    return 1;
}
