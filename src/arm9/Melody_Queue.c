// decomp: module=unk_autoload_0 addr=0x02322e1c name=Melody_Queue
#include "include/melody.h"

#pragma optimize_for_size on

void Melody_Queue(const Melody *melody)
{
    if (melody->type == MELODY_TYPE_DEFAULT) {
        G_0238ee3c.pending = &G_0233ae70;
        return;
    }
    if (Melody_GetLength(melody))
        G_0238ee3c.pending = melody;
    else
        G_0238ee3c.pending = NULL;
}
