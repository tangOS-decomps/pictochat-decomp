// decomp: module=unk_autoload_0 addr=0x02337dd8 name=SNDi_AllocCommand
// Pops one command off the free list, or returns NULL when it is empty.

#include "include/snd_command.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/snd/common/command.h"

#pragma thumb on

SNDCommand *SNDi_AllocCommand(void)
{
    u32 enabled = OS_DisableInterrupts();
    SNDCommand *command = G_023c1960.freeList;
    SNDCommand *next;

    if (command == NULL) {
        OS_RestoreInterrupts(enabled);
        return NULL;
    }

    next = command->next;
    G_023c1960.freeList = next;
    if (next == NULL) {
        G_023c1960.freeListEnd = NULL;
    }

    OS_RestoreInterrupts(enabled);
    return command;
}

