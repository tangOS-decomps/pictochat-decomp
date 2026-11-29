// decomp: module=arm7 addr=0x022c9764 name=SndSeq_GetVariablePtr
#include "include/snd_seq_player_arm7.h"

// Variables 0..15 belong to the player, 16 and up are shared by all players.

#pragma thumb on
vs16 *SndSeq_GetVariablePtr(const SNDPlayer *player, int varNo)
{
    if (G_03805838 == NULL) return NULL;
    if (varNo < SND_PLAYER_VARIABLE_NUM)
        return &G_03805838->player[player->myNo].variable[varNo];
    return &G_03805838->globalVariable[varNo - SND_PLAYER_VARIABLE_NUM];
}
