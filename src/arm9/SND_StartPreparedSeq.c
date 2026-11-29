// decomp: module=unk_autoload_0 addr=0x023376fc name=SND_StartPreparedSeq
#include "include/snd_command.h"

#pragma thumb on
void SND_StartPreparedSeq(int playerNo)
{
    PushCommand_impl(3, playerNo, 0, 0, 0);
}
