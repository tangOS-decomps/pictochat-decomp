// decomp: module=unk_autoload_0 addr=0x02327960 name=ChatSound_PlayMelody
#include "include/nitro/mi/memory.h"

#pragma thumb on
extern int G_0239fe4c[];
extern void Melody_Queue(int*);
extern void Melody_StartQueued(void);
void ChatSound_PlayMelody(int a) { MI_CpuCopy8(a, G_0239fe4c, 0x1a); Melody_Queue(G_0239fe4c); Melody_StartQueued(); }
