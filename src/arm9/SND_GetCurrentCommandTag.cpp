//cpp
// decomp: module=unk_autoload_0 addr=0x02337cac name=SND_GetCurrentCommandTag
// The tag the next flush will carry, or the last finished one when nothing
// is reserved.

#include "include/snd_command.h"

#pragma thumb on

extern "C" {

u32 SND_GetCurrentCommandTag(void)
{
    u32 tag;
    u32 enabled = OS_DisableInterrupts();

    if (G_023c1960.reserveList == NULL) {
        tag = G_023c1960.finishedTag;
    } else {
        tag = G_023c1960.currentTag;
    }

    OS_RestoreInterrupts(enabled);
    return tag;
}

}
