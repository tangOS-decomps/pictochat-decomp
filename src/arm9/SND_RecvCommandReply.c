// decomp: module=unk_autoload_0 addr=0x02337a28 name=SND_RecvCommandReply
#pragma thumb on
#include "include/snd_command.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/snd/snd.h"
#include "include/nitro/snd/common/command.h"

const SNDCommand *SND_RecvCommandReply(u32 flags)
{
    u32 enabled = OS_DisableInterrupts();
    SNDCommand *commandList;
    SNDCommand *commandListEnd;

    if (flags & SND_COMMAND_BLOCK) {
        while (G_023c1960.finishedTag == SNDi_GetFinishedCommandTag()) {
            OS_RestoreInterrupts(enabled);
            OS_SpinWaitSysCycles(50);
            enabled = OS_DisableInterrupts();
        }
    } else {
        if (G_023c1960.finishedTag == SNDi_GetFinishedCommandTag()) {
            OS_RestoreInterrupts(enabled);
            return NULL;
        }
    }

    commandList = G_023c1984[G_023c1960.queueRead];
    G_023c1960.queueRead++;
    if (G_023c1960.queueRead > SND_PXI_FIFO_MESSAGE_BUFSIZE) {
        G_023c1960.queueRead = 0;
    }

    commandListEnd = commandList;
    while (commandListEnd->next != NULL) {
        commandListEnd = commandListEnd->next;
    }

    if (G_023c1960.freeListEnd != NULL) {
        G_023c1960.freeListEnd->next = commandList;
    } else {
        G_023c1960.freeList = commandList;
    }
    G_023c1960.freeListEnd = commandListEnd;
    G_023c1960.waitingCount--;
    G_023c1960.finishedTag++;

    OS_RestoreInterrupts(enabled);
    return commandList;
}
