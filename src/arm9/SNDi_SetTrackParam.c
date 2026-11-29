// decomp: module=unk_autoload_0 addr=0x023378fc name=SNDi_SetTrackParam
#include "include/nitro/snd/snd.h"

#pragma thumb on
extern void PushCommand_impl(int, int, int, int, int);
void SNDi_SetTrackParam(int a, int b, int c, int d, int e)
{
    PushCommand_impl(7, ((e << 24) | a), b, c, d);
}
