// decomp: module=unk_autoload_0 addr=0x02327874 name=ChatSound_Init
#include "include/nitro/mi/memory.h"
#include "include/melody.h"
#include "include/pen_sound.h"

// Initialisation step: runs Melody_Init, clears the chat melody buffer
// (G_0239fe4c, through MI_CpuFill8) and the pen sound (G_0239fe38, through
// MIi_CpuClearFast), then sets up the pen sound's handle.
//
// The two fill helpers live in ARM code, so the ROM reaches them with `blx`
// where a Thumb-to-Thumb call would use `bl`. Both are relocation slots, so the
// encodings compare equal either way.

#pragma thumb on

void ChatSound_Init(void)
{
    Melody_Init();
    MI_CpuFill8(&G_0239fe4c, 0, sizeof(Melody));
    MIi_CpuClearFast(0, &G_0239fe38, sizeof(PenSound));
    NNS_SndHandleInit(&G_0239fe38.handle);
}
