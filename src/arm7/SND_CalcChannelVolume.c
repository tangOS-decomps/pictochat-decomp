// decomp: module=arm7 addr=0x022c7a5c name=SND_CalcChannelVolume
// flags: -O4,s
#include "include/nitro/os/systemCall.h"
#include "include/nitro/snd/snd.h"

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
