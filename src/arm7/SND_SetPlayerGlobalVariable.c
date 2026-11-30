// decomp: module=arm7 addr=0x022c9a40 name=SND_SetPlayerGlobalVariable
// flags: -O4,s
#include "include/snd_seq_player_arm7.h"

#pragma thumb on

void SND_SetPlayerGlobalVariable(int varNo, s16 var)
{
    G_03805838->globalVariable[varNo] = var;
}
