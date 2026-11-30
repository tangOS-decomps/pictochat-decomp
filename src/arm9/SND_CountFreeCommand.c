// decomp: module=unk_autoload_0 addr=0x02337d0c name=SND_CountFreeCommand

#include "include/snd_command.h"
#include "include/nitro/os/interrupt.h"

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
