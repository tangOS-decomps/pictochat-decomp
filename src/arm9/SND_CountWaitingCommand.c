// Commands neither free nor reserved are sitting with the ARM7.

#include "include/snd_command.h"

#pragma thumb on

int SND_CountWaitingCommand(void)
{
    int freeCount = SND_CountFreeCommand();
    int reservedCount = SND_CountReservedCommand();

    return SND_COMMAND_NUM - freeCount - reservedCount;
}

