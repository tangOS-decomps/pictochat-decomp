#include "include/snd_command.h"
#include "include/nitro/os/interrupt.h"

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
