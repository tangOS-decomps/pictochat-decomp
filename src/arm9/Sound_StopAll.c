// decomp: module=unk_autoload_0 addr=0x0232098c name=Sound_StopAll
#include "include/sound.h"

void Sound_StopAll(int fadeFrames)
{
    NNS_SndPlayerStopSeqAll(fadeFrames);
}
