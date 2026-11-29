// decomp: module=arm7 addr=0x022c8518 name=SND_GetLockedChannel
// flags: -O4,s

#pragma thumb on

extern unsigned int G_03805814[2];

unsigned int SND_GetLockedChannel(unsigned int flags)
{
    if (flags & 1)
        return G_03805814[0];
    return G_03805814[1];
}
