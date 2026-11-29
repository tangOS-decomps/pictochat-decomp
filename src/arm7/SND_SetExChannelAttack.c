// decomp: module=arm7 addr=0x022c8238 name=SND_SetExChannelAttack
#include "include/nitro/snd/snd.h"

// Stores a remapped attack rate: below 0x6d the value is complemented
// directly, at or above it the value comes from the lookup table at G_038045f4
// indexed from the top.

#pragma thumb on
extern const u8 G_038045f4[];          // attack table for the top of the range
void SND_SetExChannelAttack(SNDExChannel *chp, int attack)
{
    u8 v;
    if (attack < 0x6d) v = (u8)(0xff - attack);
    else v = G_038045f4[0x7f - attack];
    chp->attack = v;
}
