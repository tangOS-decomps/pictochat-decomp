#include "include/snd_command.h"

#pragma thumb on
void SND_StopSeq(int playerNo)
{
    PushCommand_impl(1, playerNo, 0, 0, 0);
}
