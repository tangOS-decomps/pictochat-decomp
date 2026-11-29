// decomp: module=unk_autoload_0 addr=0x02320b80 name=Oam_ClearAll
#pragma optimize_for_size on
#include "include/oam_buffer.h"

void Oam_ClearAll(void)
{
    G_0236c8a8.sub.entryCount = 0;
    G_0236c8a8.main.entryCount = 0;
    G_0236c8a8.sub.affineCount = 0;
    G_0236c8a8.main.affineCount = 0;
    G_0236c8a8.transferPending = FALSE;
}
