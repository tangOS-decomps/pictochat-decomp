// decomp: module=unk_autoload_0 addr=0x02327874 name=ChatSound_Init
#include "include/nitro/mi/memory.h"

// Initialisation step: runs Melody_Init, then clears/fills two adjacent
// structures in RAM - 0x1a bytes at G_0239fe4c through MI_CpuFill8 and 0x14
// bytes at G_0239fe38 through MIi_CpuClearFast - and hands the second to
// NNS_SndHandleInit.
//
// The two fill helpers live in ARM code, so the ROM reaches them with `blx`
// where a Thumb-to-Thumb call would use `bl`. Both are relocation slots, so the
// encodings compare equal either way.

#pragma thumb on
extern int G_0239fe4c[];
extern int G_0239fe38[];
extern void Melody_Init(void);
extern void NNS_SndHandleInit(int *);

void ChatSound_Init(void)
{
    Melody_Init();
    MI_CpuFill8(G_0239fe4c, 0, 0x1a);
    MIi_CpuClearFast(0, G_0239fe38, 0x14);
    NNS_SndHandleInit(G_0239fe38);
}
