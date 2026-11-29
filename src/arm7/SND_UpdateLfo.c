// decomp: module=arm7 addr=0x022c8590 name=SND_UpdateLfo
// flags: -O4,s

// Counts down the LFO delay, then advances the phase by speed << 6 (high byte
// wraps at 128 sine steps, low byte keeps the fraction).

#pragma thumb on

#include "include/snd_exchannel_arm7.h"

void SND_UpdateLfo(SNDLfo *lfo)
{
    if (lfo->delayCounter < lfo->param.delay) {
        lfo->delayCounter++;
    } else {
        unsigned int tmp = lfo->counter;
        tmp += lfo->param.speed << 6;
        tmp >>= 8;
        while (tmp >= 0x80)
            tmp -= 0x80;
        lfo->counter += lfo->param.speed << 6;
        lfo->counter &= 0xff;
        lfo->counter |= tmp << 8;
    }
}
