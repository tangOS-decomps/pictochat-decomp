// decomp: module=unk_autoload_0 addr=0x02337ad0 name=SND_AllocCommand
#pragma thumb on
#include "include/snd_command.h"
#include "include/nitro/snd/snd.h"
#include "include/nitro/snd/common/command.h"

SNDCommand *SND_AllocCommand(u32 flags)
{
    SNDCommand *command;

    if (!SNDi_IsCommandAvailable()) {
        return NULL;
    }
    command = SNDi_AllocCommand();
    if (command != NULL) {
        return command;
    }
    if ((flags & SND_COMMAND_BLOCK) == 0) {
        return NULL;
    }
    if (SND_CountWaitingCommand() > 0) {
        while (SND_RecvCommandReply(SND_COMMAND_NOBLOCK) != NULL) {
        }
        command = SNDi_AllocCommand();
        if (command != NULL) {
            return command;
        }
    } else {
        SND_FlushCommand(SND_COMMAND_BLOCK);
    }
    SNDi_RequestCommandProc();
    do {
        SND_RecvCommandReply(SND_COMMAND_BLOCK);
        command = SNDi_AllocCommand();
    } while (command == NULL);
    return command;
}
