// flags: -O4,p
#include "include/snd_command.h"
#include "include/nitro/snd/snd.h"
#include "include/nitro/snd/common/command.h"
#include "include/nitro/snd/common/work.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/pxi/fifo.h"

#pragma push
#pragma thumb on
// The pool-linking loop only keeps its shape with these off.
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
#pragma opt_common_subs off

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
    SNDi_CommandBlock.commandArray[SND_COMMAND_NUM - 1].next = NULL;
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
#pragma pop

#pragma push
#pragma thumb on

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
#pragma pop

#pragma push
#pragma thumb on

SNDCommand *SND_AllocCommand(u32 flags)
{
    SNDCommand *command;

    if (!SNDi_IsCommandAvailable()) {
        return NULL;
    }
    command = SNDi_AllocCommand();
    if (command != NULL) {
        return command;
    }
    if ((flags & SND_COMMAND_BLOCK) == 0) {
        return NULL;
    }
    if (SND_CountWaitingCommand() > 0) {
        while (SND_RecvCommandReply(SND_COMMAND_NOBLOCK) != NULL) {
        }
        command = SNDi_AllocCommand();
        if (command != NULL) {
            return command;
        }
    } else {
        SND_FlushCommand(SND_COMMAND_BLOCK);
    }
    SNDi_RequestCommandProc();
    do {
        SND_RecvCommandReply(SND_COMMAND_BLOCK);
        command = SNDi_AllocCommand();
    } while (command == NULL);
    return command;
}
#pragma pop

#pragma push
#pragma thumb on

void SND_PushCommand(SNDCommand *command)
{
    u32 enabled = OS_DisableInterrupts();

    if (G_023c1960.reserveListEnd == NULL) {
        G_023c1960.reserveList = command;
        G_023c1960.reserveListEnd = command;
    } else {
        G_023c1960.reserveListEnd->next = command;
        G_023c1960.reserveListEnd = command;
    }
    command->next = NULL;
    OS_RestoreInterrupts(enabled);
}
#pragma pop

#pragma push
// Hands the reserved command list to the ARM7 over the sound PXI channel.
// Returns FALSE when the queue is full or the FIFO is busy and the caller
// asked not to block.

#pragma thumb on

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
#pragma pop

#pragma push
// Waits until the ARM7 has finished the command list carrying `tag`.

#pragma thumb on

void SND_WaitForCommandProc(u32 tag)
{
    if (SND_IsFinishedCommandTag(tag)) {
        return;
    }

    while (SND_RecvCommandReply(SND_COMMAND_NOBLOCK) != NULL) {
    }
    if (SND_IsFinishedCommandTag(tag)) {
        return;
    }

    SNDi_RequestCommandProc();
    if (SND_IsFinishedCommandTag(tag)) {
        return;
    }

    do {
        SND_RecvCommandReply(SND_COMMAND_BLOCK);
    } while (!SND_IsFinishedCommandTag(tag));
}
#pragma pop

#pragma push
// The tag the next flush will carry, or the last finished one when nothing
// is reserved.

#pragma thumb on

u32 SND_GetCurrentCommandTag(void)
{
    u32 tag;
    u32 enabled = OS_DisableInterrupts();

    if (G_023c1960.reserveList == NULL) {
        tag = G_023c1960.finishedTag;
    } else {
        tag = G_023c1960.currentTag;
    }

    OS_RestoreInterrupts(enabled);
    return tag;
}
#pragma pop

#pragma push
// Tags wrap around, so "finished" means the tag is no more than half the
// counter range ahead of the last tag the ARM7 reported.

#pragma thumb on

BOOL SND_IsFinishedCommandTag(u32 tag)
{
    u32 enabled = OS_DisableInterrupts();
    BOOL result;

    if (tag > G_023c1960.finishedTag) {
        if (tag - G_023c1960.finishedTag < 0x80000000) {
            result = FALSE;
        } else {
            result = TRUE;
        }
    } else {
        if (G_023c1960.finishedTag - tag < 0x80000000) {
            result = TRUE;
        } else {
            result = FALSE;
        }
    }

    OS_RestoreInterrupts(enabled);
    return result;
}
#pragma pop

int SND_CountFreeCommand(void)
{
    u32 enabled = OS_DisableInterrupts();
    int count = 0;
    SNDCommand *command = G_023c1960.freeList;

    while (command != NULL) {
        command = command->next;
        count++;
    }

    OS_RestoreInterrupts(enabled);
    return count;
}

int SND_CountReservedCommand(void)
{
    u32 enabled = OS_DisableInterrupts();
    int count = 0;
    SNDCommand *command = G_023c1960.reserveList;

    while (command != NULL) {
        command = command->next;
        count++;
    }

    OS_RestoreInterrupts(enabled);
    return count;
}

#pragma push
// Commands neither free nor reserved are sitting with the ARM7.

#pragma thumb on

int SND_CountWaitingCommand(void)
{
    int freeCount = SND_CountFreeCommand();
    int reservedCount = SND_CountReservedCommand();

    return SND_COMMAND_NUM - freeCount - reservedCount;
}
#pragma pop
