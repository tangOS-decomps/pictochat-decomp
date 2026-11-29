//cpp
// decomp: module=unk_autoload_0 addr=0x02337ccc name=SND_IsFinishedCommandTag
// Tags wrap around, so "finished" means the tag is no more than half the
// counter range ahead of the last tag the ARM7 reported.

#include "include/snd_command.h"

#pragma thumb on

extern "C" {

BOOL SND_IsFinishedCommandTag(u32 tag)
{
    u32 enabled = OS_DisableInterrupts();
    BOOL result;

    if (tag > G_023c1960.finishedTag) {
        if (tag - G_023c1960.finishedTag < 0x80000000) {
            result = FALSE;
        } else {
            result = TRUE;
        }
    } else {
        if (G_023c1960.finishedTag - tag < 0x80000000) {
            result = TRUE;
        } else {
            result = FALSE;
        }
    }

    OS_RestoreInterrupts(enabled);
    return result;
}

}
