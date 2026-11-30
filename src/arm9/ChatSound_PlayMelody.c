// decomp: module=unk_autoload_0 addr=0x02327960 name=ChatSound_PlayMelody
// Copies melody into the chat screen's melody buffer and starts playing it.
#include "include/melody.h"
#include "include/nitro/mi/memory.h"

#pragma thumb on

void ChatSound_PlayMelody(const Melody *melody)
{
    MI_CpuCopy8(melody, &G_0239fe4c, sizeof(Melody));
    Melody_Queue(&G_0239fe4c);
    Melody_StartQueued();
}
