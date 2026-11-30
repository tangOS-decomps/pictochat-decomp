#include "include/pen_sound.h"

void PenSound_Stop(void)
{
    NNS_SndPlayerStopSeq(&G_0239fe38.handle, 0);
}
