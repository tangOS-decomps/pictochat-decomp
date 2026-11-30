// decomp: module=unk_autoload_0 addr=0x023278e0 name=PenSound_Stop
#include "include/pen_sound.h"

void PenSound_Stop(void)
{
    NNS_SndPlayerStopSeq(&G_0239fe38.handle, 0);
}
