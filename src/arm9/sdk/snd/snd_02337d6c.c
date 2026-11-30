// flags: -O4,p
#include "include/snd_command.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/snd/common/command.h"
#include "include/pxi_fifo.h"
#include "include/nitro/os/system.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/snd/snd.h"

#pragma push
// The ARM7 sends alarm notifications over the sound PXI channel.

#pragma thumb on

void SNDi_PxiFifoCallback(int tag, u32 data, BOOL err)
{
    u32 enabled = OS_DisableInterrupts();

    SNDi_CallAlarmHandler((int)data);
    OS_RestoreInterrupts(enabled);
}
#pragma pop

#pragma push
// Hooks the sound PXI channel and waits for the ARM7 side to register its
// own callback.

#pragma thumb on

void SNDi_InitPXI(void)
{
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_SOUND, SNDi_PxiFifoCallback);

    if (SNDi_IsCommandAvailable() && !PXI_IsCallbackReady(PXI_FIFO_TAG_SOUND, PXI_PROC_ARM7)) {
        do {
            OS_SpinWaitSysCycles(50);
        } while (!PXI_IsCallbackReady(PXI_FIFO_TAG_SOUND, PXI_PROC_ARM7));
    }
}
#pragma pop

#pragma push
// An empty sound message asks the ARM7 to process its command queue now.

#pragma thumb on

void SNDi_RequestCommandProc(void)
{
    int result;

    do {
        result = PXI_SendWordByFifo(PXI_FIFO_TAG_SOUND, 0, FALSE);
    } while (result < 0);
}
#pragma pop

#pragma push
// Pops one command off the free list, or returns NULL when it is empty.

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
#pragma pop

#pragma push
// verify: python tools/match.py --c src/arm9/SNDi_IsCommandAvailable.c --func SNDi_IsCommandAvailable --addr 0x02337e08 --size 0x30 --module unk_autoload_0 --version 2.0/sp1

// Probes the 0x04fff200 mailbox under the OS_DisableInterrupts/94 lock pair: writes
// 0x10 and reports whether anything reads back (always 1 when OS_IsRunOnDebugger
// says the channel is closed).

#pragma thumb on
int SNDi_IsCommandAvailable(void)
{
    int s;
    int v;

    if (OS_IsRunOnDebugger() == 0) return 1;
    s = OS_DisableInterrupts();
    *(volatile unsigned int *)0x04fff200 = 0x10;
    v = *(volatile unsigned int *)0x04fff200;
    OS_RestoreInterrupts(s);
    if (v != 0) return 1;
    return 0;
}
#pragma pop
