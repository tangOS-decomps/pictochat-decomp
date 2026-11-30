// Start position for walking a bank's instruments with SND_GetNextInstData.

#include "include/snd_bank.h"

#pragma thumb on

SNDInstPos SND_GetFirstInstDataPos(const SNDBankData *bank)
{
    SNDInstPos pos;

    pos.prgNo = 0;
    pos.index = 0;
    return pos;
}

