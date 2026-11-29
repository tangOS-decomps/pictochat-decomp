// decomp: module=unk_autoload_0 addr=0x02337930 name=PushCommand_impl
// verify: python tools/match.py --c src/arm9/PushCommand_impl.c --func PushCommand_impl --addr 0x02337930 --size 0x26 --module unk_autoload_0 --version 2.0/sp1
#include "include/snd_command.h"

// Fills a fresh node with the five caller words and queues it.

#pragma thumb on
void PushCommand_impl(int id, u32 arg0, u32 arg1, u32 arg2, u32 arg3)
{
    SNDCommand *command = SND_AllocCommand(SND_COMMAND_BLOCK);

    if (command == NULL) return;
    command->id = id;
    command->arg[0] = arg0;
    command->arg[1] = arg1;
    command->arg[2] = arg2;
    command->arg[3] = arg3;
    SND_PushCommand(command);
}
