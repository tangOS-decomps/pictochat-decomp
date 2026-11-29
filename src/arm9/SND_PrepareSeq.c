// decomp: module=unk_autoload_0 addr=0x023376e0 name=SND_PrepareSeq
#include "include/snd_command.h"

// Forwards its four arguments to the PushCommand_impl dispatcher under opcode 2.

#pragma thumb on
void SND_PrepareSeq(int playerNo, const void *seqBase, u32 seqOffset, const void *bank)
{
    PushCommand_impl(2, playerNo, (u32)seqBase, seqOffset, (u32)bank);
}
