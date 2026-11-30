// flags: -O4,s
#include "include/nitro/os/systemCall.h"
#include "include/nitro/snd/snd.h"

#pragma push
// Turns a level in decibels (clamped to -723..0) into the channel volume byte
// plus the shift that extends its range.

#pragma thumb on

u16 SND_CalcChannelVolume(int dB)
{
    int vol;
    int shift;

    if (dB < -723)
        dB = -723;
    else if (dB > 0)
        dB = 0;
    vol = SVC_GetVolumeTable(dB + 723);
    if (dB < -240)
        shift = 3;
    else if (dB < -120)
        shift = 2;
    else if (dB < -60)
        shift = 1;
    else
        shift = 0;
    return (unsigned short)(vol | (shift << 8));
}
#pragma pop

#pragma push
#pragma thumb on

extern const signed char G_038043bc[];

signed char SND_SinIdx(int index)
{
    if (index < 0x20)
        return G_038043bc[index];
    if (index < 0x40)
        return G_038043bc[0x40 - index];
    if (index < 0x60)
        return (signed char)-G_038043bc[index - 0x40];
    return (signed char)-G_038043bc[0x20 - (index - 0x60)];
}
#pragma pop

// NOTE: verify with --size 0x24, not the batch's 0x18 - the ROM's own 3
// trailing literal-pool words (seed pointer, multiplier, increment) sit
// right after `bx lr` and are part of the function's true byte range
// (same excluded-pool-word issue as OSi_SetTimerReserved/FUN_022c4854).
// LCG PRNG step: classic Numerical-Recipes constants (0x19660D / 0x3C6EF35F).

extern unsigned int G_03804948;

unsigned short SND_CalcRandom(void)
{
    unsigned int v = G_03804948 * 0x0019660D + 0x3C6EF35F;
    G_03804948 = v;
    return (unsigned short)(v >> 16);
}
