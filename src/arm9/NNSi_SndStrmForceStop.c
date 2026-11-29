// decomp: module=unk_autoload_0 addr=0x0232ef7c name=NNSi_SndStrmForceStop
#include "include/nns_snd.h"


// Stops the stream timer, waits until the ARM7 has processed it, and frees the
// stream's alarm.
void NNSi_SndStrmForceStop(NNSSndStrm *stream)
{
    u32 commandTag;

    if (stream->startFlag) {
        FUN_02337784(stream->chBitFlag, 0, 1 << stream->alarmNo, 0);
        FUN_02339890(&stream->preSleepCallback);
        FUN_023398a0(&stream->postSleepCallback);
        stream->startFlag = FALSE;

        commandTag = FUN_02337cac();
        FUN_02337b54(SND_COMMAND_BLOCK);
        FUN_02337c68(commandTag);
    }
    NNSi_SndStrmShutdown(stream);
}
