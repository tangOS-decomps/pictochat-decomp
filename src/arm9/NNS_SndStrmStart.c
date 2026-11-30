#include "include/nns_snd.h"
#include "include/nns_sndarc_strm.h"

void NNS_SndStrmStart(NNSSndStrm *stream)
{
    SND_StartTimer(stream->chBitFlag, 0, 1 << stream->alarmNo, 0);
    if (!stream->startFlag) {
        PM_PrependPreSleepCallback(&stream->preSleepCallback);
        PM_AppendPostSleepCallback(&stream->postSleepCallback);
        stream->startFlag = TRUE;
    }
}
