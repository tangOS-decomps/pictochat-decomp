// decomp: module=unk_autoload_0 addr=0x023378fc name=SNDi_SetTrackParam
#include "include/snd_command.h"

#pragma thumb on
// The player number and the field size travel packed in one argument.
void SNDi_SetTrackParam(int playerNo, u32 trackBitMask, u32 offset, u32 data, int size)
{
    PushCommand_impl(7, (u32)playerNo | (size << 24), trackBitMask, offset, data);
}
