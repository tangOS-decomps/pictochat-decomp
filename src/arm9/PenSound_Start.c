// decomp: module=unk_autoload_0 addr=0x023278ac name=PenSound_Start
#include "include/pen_sound.h"

#pragma thumb on
#pragma optimize_for_size on

#define PEN_SOUND_PEN 0xd
#define PEN_SOUND_ERASER 0xe

void PenSound_Start(int seq)
{
    G_0239fe38.frames = 0;
    NNS_SndArcPlayerStartSeqArc(&PenSound_0239fe38.handle, 0, seq);
    switch (seq) {
    case PEN_SOUND_PEN:
        G_0239fe38.gain = 2;
        break;
    case PEN_SOUND_ERASER:
        G_0239fe38.gain = 10;
        break;
    }
}
