// decomp: module=unk_autoload_0 addr=0x023376cc name=SND_StopSeq
#include "include/snd_command.h"

#pragma thumb on
void SND_StopSeq(int playerNo)
{
    PushCommand_impl(1, playerNo, 0, 0, 0);
}
