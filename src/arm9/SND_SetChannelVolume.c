// decomp: module=unk_autoload_0 addr=0x02337848 name=SND_SetChannelVolume
#include "include/nitro/snd/snd.h"

extern void PushCommand_impl(int, int, int, int, int);

void SND_SetChannelVolume(int a, int b, int c)
{
    PushCommand_impl(20, a, b, c, 0);
}
