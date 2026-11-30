// decomp: module=unk_autoload_0 addr=0x02330108 name=NNSi_SndArcStrmCancelCommands
#include "include/nns_sndarc_strm.h"
#include "include/nitro/os/interrupt.h"

// Drops every queued command for this player from the list.
void NNSi_SndArcStrmCancelCommands(NNSFndList *list, NNSSndArcStrmPlayer *player)
{
    u32 enabled = OS_DisableInterrupts();
    NNSiSndArcStrmCommand *command = NNS_FndGetNextListObject(list, NULL);
    NNSiSndArcStrmCommand *next;

    while (command != NULL) {
        next = NNS_FndGetNextListObject(list, command);
        if (command->player == player) {
            NNS_FndRemoveListObject(list, command);
            NNSi_SndArcStrmFreeCommand(command);
        }
        command = next;
    }

    OS_RestoreInterrupts(enabled);
}
