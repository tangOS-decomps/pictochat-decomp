#include "include/sound.h"

void Sound_StopAll(int fadeFrames)
{
    NNS_SndPlayerStopSeqAll(fadeFrames);
}
