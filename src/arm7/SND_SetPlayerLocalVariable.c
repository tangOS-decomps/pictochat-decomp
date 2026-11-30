// decomp: module=arm7 addr=0x022c9a24 name=SND_SetPlayerLocalVariable
// flags: -O4,s
#include "include/snd_seq_player_arm7.h"

#pragma thumb on

void SND_SetPlayerLocalVariable(int playerNo, int varNo, s16 var)
{
    G_03805838->player[playerNo].variable[varNo] = var;
}
