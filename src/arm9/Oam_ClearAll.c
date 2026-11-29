// decomp: module=unk_autoload_0 addr=0x02320b80 name=Oam_ClearAll
#pragma optimize_for_size on
#include "include/oam_buffer.h"

void Oam_ClearAll(void)
{
    gOamSystem.sub.entryCount = 0;
    gOamSystem.main.entryCount = 0;
    gOamSystem.sub.unk_604 = 0;
    gOamSystem.main.unk_604 = 0;
    gOamSystem.transferPending = FALSE;
}
