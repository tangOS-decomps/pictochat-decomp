// decomp: module=unk_autoload_0 addr=0x0232eef0 name=NNS_SndStrmStart
#include "include/nns_snd.h"

void NNS_SndStrmStart(NNSSndStrm *stream)
{
    FUN_02337768(stream->chBitFlag, 0, 1 << stream->alarmNo, 0);
    if (!stream->startFlag) {
        FUN_0233984c(&stream->preSleepCallback);
        FUN_02339864(&stream->postSleepCallback);
        stream->startFlag = TRUE;
    }
}
