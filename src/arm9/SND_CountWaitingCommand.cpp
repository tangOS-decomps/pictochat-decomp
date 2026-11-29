//cpp
// decomp: module=unk_autoload_0 addr=0x02337d54 name=SND_CountWaitingCommand
// Commands neither free nor reserved are sitting with the ARM7.

#include "include/snd_command.h"

#pragma thumb on

extern "C" {

int SND_CountWaitingCommand(void)
{
    int freeCount = SND_CountFreeCommand();
    int reservedCount = SND_CountReservedCommand();

    return SND_COMMAND_NUM - freeCount - reservedCount;
}

}
