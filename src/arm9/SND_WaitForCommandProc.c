// decomp: module=unk_autoload_0 addr=0x02337c68 name=SND_WaitForCommandProc
// Waits until the ARM7 has finished the command list carrying `tag`.

#include "include/snd_command.h"
#include "include/nitro/snd/snd.h"
#include "include/nitro/snd/common/command.h"

#pragma thumb on

void SND_WaitForCommandProc(u32 tag)
{
    if (SND_IsFinishedCommandTag(tag)) {
        return;
    }

    while (SND_RecvCommandReply(SND_COMMAND_NOBLOCK) != NULL) {
    }
    if (SND_IsFinishedCommandTag(tag)) {
        return;
    }

    SNDi_RequestCommandProc();
    if (SND_IsFinishedCommandTag(tag)) {
        return;
    }

    do {
        SND_RecvCommandReply(SND_COMMAND_BLOCK);
    } while (!SND_IsFinishedCommandTag(tag));
}

