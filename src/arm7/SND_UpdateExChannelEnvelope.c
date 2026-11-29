// decomp: module=arm7 addr=0x022c81d4 name=SND_UpdateExChannelEnvelope
// flags: -O4,s

// Steps the attack/decay/sustain/release envelope on a periodic tick and returns
// the current envelope level.

#pragma thumb on

#include "include/snd_exchannel_arm7.h"

extern const short G_038043e0[128];

int SND_UpdateExChannelEnvelope(SNDExChannel *chp, int doPeriodicProc)
{
    if (doPeriodicProc) {
        switch (chp->envStatus) {
        case 0:
            chp->envDecay = -((-chp->envDecay * chp->attack) >> 8);
            if (chp->envDecay == 0)
                chp->envStatus = 1;
            break;
        case 1: {
            int sustain = G_038043e0[chp->sustain] << 7;
            chp->envDecay -= chp->decay;
            if (chp->envDecay <= sustain) {
                chp->envDecay = sustain;
                chp->envStatus = 2;
            }
            break;
        }
        case 2:
            break;
        case 3:
            chp->envDecay -= chp->release;
            break;
        }
    }
    return chp->envDecay >> 7;
}
