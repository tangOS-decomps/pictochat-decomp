// flags: -O4,s
#include "include/snd_exchannel_arm7.h"

#pragma push
// Maps a 0..0x7f index onto a 16-bit period. The two topmost slots are
// saturated specials (0x7f -> 0xffff, 0x7e -> 0x3c00, which would otherwise
// divide by zero); below 0x32 the answer is the cheap linear 2*n+1, and the
// rest go through the reciprocal helper as 0x1e00 / (0x7e - n).
// Every arm funnels into one shared epilogue, so this has to be written as a
// single result variable with one return - four separate `return`s make mwcc
// emit four copies of the pop/pop/bx tail (exactly 0xc bytes too many).

#pragma thumb on

extern int FUN_022c8640(int num, int den);

u16 SndEx_CalcDecayCoeff(int n)
{
    unsigned short r;
    if (n == 0x7f) {
        r = 0xffff;
    } else if (n == 0x7e) {
        r = 0x3c00;
    } else if (n < 0x32) {
        r = (unsigned short)(n * 2 + 1);
    } else {
        r = (unsigned short)FUN_022c8640(0x1e00, 0x7e - n);
    }
    return r;
}
#pragma pop

// Starts the attack phase and the LFO from zero; the channel goes live on the
// next update.
void SndEx_StartChannel(SNDExChannel *chp, s32 length)
{
    chp->envDecay = -92544;
    chp->envStatus = SND_ENV_ATTACK;
    chp->length = length;
    chp->lfo.counter = 0;
    chp->lfo.delayCounter = 0;
    chp->startFlag = TRUE;
    chp->activeFlag = TRUE;
}
