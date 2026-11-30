// decomp: module=unk_autoload_0 addr=0x02337b2c name=SND_PushCommand
#pragma thumb on
#include "include/snd_command.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/snd/snd.h"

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
