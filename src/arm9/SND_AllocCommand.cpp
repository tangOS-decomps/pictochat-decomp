//cpp
// decomp: module=unk_autoload_0 addr=0x02337ad0 name=SND_AllocCommand
#pragma thumb on
#include "include/snd_command.h"

extern "C" BOOL FUN_02337e08(void);
extern "C" SNDCommand *FUN_02337dd8(void);
extern "C" int FUN_02337d54(void);
extern "C" void FUN_02337dc0(void);

extern "C" SNDCommand *SND_AllocCommand(u32 flags)
{
    SNDCommand *command;

    if (!FUN_02337e08()) {
        return NULL;
    }
    command = FUN_02337dd8();
    if (command != NULL) {
        return command;
    }
    if ((flags & SND_COMMAND_BLOCK) == 0) {
        return NULL;
    }
    if (FUN_02337d54() > 0) {
        while (SND_RecvCommandReply(SND_COMMAND_NOBLOCK) != NULL) {
        }
        command = FUN_02337dd8();
        if (command != NULL) {
            return command;
        }
    } else {
        SND_FlushCommand(SND_COMMAND_BLOCK);
    }
    FUN_02337dc0();
    do {
        SND_RecvCommandReply(SND_COMMAND_BLOCK);
        command = FUN_02337dd8();
    } while (command == NULL);
    return command;
}
