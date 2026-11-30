// decomp: module=unk_autoload_0 addr=0x023377c4 name=SND_SetupCapture
#include "include/snd_command.h"

#pragma thumb on

void SND_SetupCapture(int capture, int format, void *buffer, u32 length, BOOL loopFlag,
                      int in, int out)
{
    PushCommand_impl(0x11, (u32)buffer, length,
        (capture << 31) | (format << 30) | (loopFlag << 29) | (in << 28) | (out << 27),
        0);
}
