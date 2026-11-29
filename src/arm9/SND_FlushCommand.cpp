//cpp
// decomp: module=unk_autoload_0 addr=0x02337b54 name=SND_FlushCommand
// Hands the reserved command list to the ARM7 over the sound PXI channel.
// Returns FALSE when the queue is full or the FIFO is busy and the caller
// asked not to block.

#include "include/snd_command.h"

#pragma thumb on

extern "C" {

#define SND_COMMAND_IMMEDIATE 2
#define PXI_FIFO_TAG_SOUND    7

void DC_FlushRange(const void *start, u32 size);
int FUN_0233831c(int tag, u32 data, BOOL err);
void FUN_02337dc0(void);

BOOL SND_FlushCommand(u32 flags)
{
    u32 enabled = OS_DisableInterrupts();

    if (G_023c1960.reserveList == NULL) {
        OS_RestoreInterrupts(enabled);
        return TRUE;
    }

    if (G_023c1960.waitingCount >= SND_PXI_FIFO_MESSAGE_BUFSIZE) {
        if ((flags & SND_COMMAND_BLOCK) == 0) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        do {
            SND_RecvCommandReply(SND_COMMAND_BLOCK);
        } while (G_023c1960.waitingCount >= SND_PXI_FIFO_MESSAGE_BUFSIZE);

        if (G_023c1960.reserveList == NULL) {
            OS_RestoreInterrupts(enabled);
            return TRUE;
        }
    }

    DC_FlushRange(G_023c1c40, sizeof(G_023c1c40));

    if (FUN_0233831c(PXI_FIFO_TAG_SOUND, (u32)G_023c1960.reserveList, FALSE) < 0) {
        if ((flags & SND_COMMAND_BLOCK) == 0) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        while (G_023c1960.waitingCount >= SND_PXI_FIFO_MESSAGE_BUFSIZE
               || FUN_0233831c(PXI_FIFO_TAG_SOUND, (u32)G_023c1960.reserveList, FALSE) < 0) {
            OS_RestoreInterrupts(enabled);
            SND_RecvCommandReply(SND_COMMAND_NOBLOCK);
            enabled = OS_DisableInterrupts();
            DC_FlushRange(G_023c1c40, sizeof(G_023c1c40));
            if (G_023c1960.reserveList == NULL) {
                OS_RestoreInterrupts(enabled);
                return TRUE;
            }
        }
    }

    G_023c1984[G_023c1960.queueWrite] = G_023c1960.reserveList;
    G_023c1960.queueWrite++;
    if (G_023c1960.queueWrite > SND_PXI_FIFO_MESSAGE_BUFSIZE) {
        G_023c1960.queueWrite = 0;
    }
    G_023c1960.reserveList = NULL;
    G_023c1960.reserveListEnd = NULL;
    G_023c1960.waitingCount++;
    G_023c1960.currentTag++;

    OS_RestoreInterrupts(enabled);

    if (flags & SND_COMMAND_IMMEDIATE) {
        FUN_02337dc0();
    }
    return TRUE;
}

}
