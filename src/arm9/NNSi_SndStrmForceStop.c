// decomp: module=unk_autoload_0 addr=0x0232ef7c name=NNSi_SndStrmForceStop
#include "include/nns_snd.h"
#include "include/nitro/spi/pm.h"
#include "include/nitro/snd/snd.h"

// Stops the stream timer, waits until the ARM7 has processed it, and frees the
// stream's alarm.
void NNSi_SndStrmForceStop(NNSSndStrm *stream)
{
    u32 commandTag;

    if (stream->startFlag) {
        SND_StopTimer(stream->chBitFlag, 0, 1 << stream->alarmNo, 0);
        PM_DeletePreSleepCallback(&stream->preSleepCallback);
        PM_DeletePostSleepCallback(&stream->postSleepCallback);
        stream->startFlag = FALSE;

        commandTag = SND_GetCurrentCommandTag();
        SND_FlushCommand(SND_COMMAND_BLOCK);
        SND_WaitForCommandProc(commandTag);
    }
    NNSi_SndStrmShutdown(stream);
}
