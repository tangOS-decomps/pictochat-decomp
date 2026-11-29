// decomp: module=unk_autoload_0 addr=0x023379a0 name=SND_CommandInit
#pragma thumb on
// The pool-linking loop only keeps its shape with these off.
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
#pragma opt_common_subs off
#include "include/snd_command.h"
#include "include/nitro/snd/snd.h"

// The command pool sits 0x2e0 bytes into the same block as the command
// state; addressing its last entry through that block gives the ROM's
// split constant (base+0x1a80, +0x48).
typedef struct SNDCommandBlock {
    SNDCommandState state;
    u8 unk_24[0x2e0 - sizeof(SNDCommandState)];
    SNDCommand commandArray[SND_COMMAND_NUM];
} SNDCommandBlock;
#define sBlock (*(struct SNDCommandBlock *)&G_023c1960)

// Builds the free command list, resets the queue state, publishes the
// shared work area to the ARM7 and tells it where that is.
void SND_CommandInit(void)
{
    SNDCommand *command;
    int i;

    SNDi_InitPXI();

    G_023c1960.freeList = &G_023c1c40[0];
    for (i = 0; i < SND_COMMAND_NUM - 1; i++) {
        G_023c1c40[i].next = &G_023c1c40[i + 1];
    }
    sBlock.commandArray[SND_COMMAND_NUM - 1].next = NULL;
    G_023c1960.freeListEnd = &G_023c1c40[SND_COMMAND_NUM - 1];
    G_023c1960.reserveList = NULL;
    G_023c1960.reserveListEnd = NULL;
    G_023c1960.waitingCount = 0;
    G_023c1960.queueRead = 0;
    G_023c1960.queueWrite = 0;
    G_023c1960.currentTag = 1;
    G_023c1960.finishedTag = 0;

    G_023c34a0 = &G_023c19c0;
    SNDi_InitSharedWork(G_023c34a0);

    command = SND_AllocCommand(SND_COMMAND_BLOCK);
    if (command != NULL) {
        command->id = 0x1d;
        command->arg[0] = (u32)G_023c34a0;
        SND_PushCommand(command);
        SND_FlushCommand(SND_COMMAND_BLOCK);
    }
}
