// decomp: module=unk_autoload_0 addr=0x0233014c name=NNSi_SndArcStrmFreeCommand
#include "include/nns_sndarc_strm.h"

void NNSi_SndArcStrmFreeCommand(NNSiSndArcStrmCommand *command)
{
    u32 enabled = OS_DisableInterrupts();
    NNS_FndAppendListObject(&sFreeCommandList, command);
    OS_RestoreInterrupts(enabled);
}
