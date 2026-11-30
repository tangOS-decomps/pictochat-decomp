// flags: -O4,p
#include "include/nns_snd.h"
#include "include/nns_sndarc_strm.h"
#include "include/nitro/snd/snd.h"
#include "include/nitro/spi/pm.h"

#pragma push
#pragma thumb on

void NNS_SndStrmFreeChannel(NNSSndStrm *stream)
{
    if (stream->chBitFlag != 0) {
        NNS_SndUnlockChannel(stream->chBitFlag);
        stream->chBitFlag = 0;
        stream->numChannels = 0;
    }
}
#pragma pop

void NNS_SndStrmStart(NNSSndStrm *stream)
{
    SND_StartTimer(stream->chBitFlag, 0, 1 << stream->alarmNo, 0);
    if (!stream->startFlag) {
        PM_PrependPreSleepCallback(&stream->preSleepCallback);
        PM_AppendPostSleepCallback(&stream->postSleepCallback);
        stream->startFlag = TRUE;
    }
}

void NNS_SndStrmStop(NNSSndStrm *stream)
{
    if (stream->activeFlag)
        NNSi_SndStrmForceStop(stream);
}

void NNS_SndStrmSetVolume(NNSSndStrm *stream, int volume)
{
    int i;

    stream->volume = volume;
    for (i = 0; i < stream->numChannels; i++) {
        int chNo = stream->chNo[i];
        int chVolume = SND_CalcChannelVolume(stream->volume + sStrmChannel[chNo].volume);

        SND_SetChannelVolume(1 << chNo, chVolume & 0xff, chVolume >> 8);
    }
}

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

void NNSi_SndStrmShutdown(NNSSndStrm *stream)
{
    NNSi_SndFreeAlarm(stream->alarmNo);
    NNS_FndRemoveListObject(&sStrmList, stream);
    stream->activeFlag = FALSE;
}
