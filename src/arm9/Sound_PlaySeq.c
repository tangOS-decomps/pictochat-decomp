#include "include/sound.h"

void Sound_PlaySeq(int seq)
{
    NNS_SndArcPlayerStartSeqArc(&G_0236b73c.handle, 0, seq);
}
