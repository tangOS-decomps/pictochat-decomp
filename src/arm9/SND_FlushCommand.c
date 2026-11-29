// decomp: module=unk_autoload_0 addr=0x02337b54 name=SND_FlushCommand
// Hands the reserved command list to the ARM7 over the sound PXI channel.
// Returns FALSE when the queue is full or the FIFO is busy and the caller
// asked not to block.

#include "include/snd_command.h"
#include "include/pxi_fifo.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/snd/snd.h"

#pragma thumb on

#define SND_COMMAND_IMMEDIATE 2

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

    if (PXI_SendWordByFifo(PXI_FIFO_TAG_SOUND, (u32)G_023c1960.reserveList, FALSE) < 0) {
        if ((flags & SND_COMMAND_BLOCK) == 0) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        while (G_023c1960.waitingCount >= SND_PXI_FIFO_MESSAGE_BUFSIZE
               || PXI_SendWordByFifo(PXI_FIFO_TAG_SOUND, (u32)G_023c1960.reserveList, FALSE) < 0) {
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
        SNDi_RequestCommandProc();
    }
    return TRUE;
}

