// decomp: module=arm7 addr=0x022c84f4 name=SND_UnlockChannel
// flags: -O4,s

#pragma thumb on

extern unsigned int G_03805814[2];

void SND_UnlockChannel(unsigned int chBitMask, unsigned int flags)
{
    if (flags & 1)
        G_03805814[0] &= ~chBitMask;
    else
        G_03805814[1] &= ~chBitMask;
}
