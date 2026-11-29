// decomp: module=unk_autoload_0 addr=0x02320978 name=Sound_PlaySeq
#include "include/sound.h"

extern void NNS_SndArcPlayerStartSeqArc(u32 *handle, int player, int seq);

void Sound_PlaySeq(int seq)
{
    NNS_SndArcPlayerStartSeqArc(&G_0236b73c.handle, 0, seq);
}
