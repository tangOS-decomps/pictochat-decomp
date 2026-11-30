// flags: -O4,p
#include "include/nns_snd.h"
#include "include/nitro/snd/snd.h"

void NNS_SndInit(void)
{
    if (sSndMain.initialized)
        return;
    sSndMain.initialized = TRUE;

    SND_Init();

    sSndMain.preSleepCallback.callback = NNSi_SndBeginSleep;
    sSndMain.preSleepCallback.arg = NULL;
    sSndMain.postSleepCallback.callback = NNSi_SndEndSleep;
    sSndMain.postSleepCallback.arg = NULL;
    PM_PrependPreSleepCallback(&sSndMain.preSleepCallback);
    PM_AppendPostSleepCallback(&sSndMain.postSleepCallback);

    NNSi_SndInitResourceMgr();
    NNSi_SndCaptureInit();
    NNSi_SndPlayerInit();

    sSndMain.masterPan = -1;
    sSndMain.surroundDecayFlag = 1;
}

#pragma push
#pragma thumb on

// Once per frame: collect finished ARM7 replies, update players, capture and
// streams, then send the commands they queued.
void NNS_SndMain(void)
{
    while (SND_RecvCommandReply(SND_COMMAND_NOBLOCK) != NULL) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(SND_COMMAND_NOBLOCK);
}
#pragma pop

// Pre-sleep callback: stop capture and every channel, then wait until the
// ARM7 has run the stop command.
void NNSi_SndBeginSleep(void *arg)
{
    u32 commandTag;

    NNSi_SndCaptureBeginSleep();
    SND_StopTimer(0, 0, 0, 0);
    commandTag = SND_GetCurrentCommandTag();
    SND_FlushCommand(SND_COMMAND_BLOCK);
    SND_WaitForCommandProc(commandTag);
}

// Post-sleep callback.
void NNSi_SndEndSleep(void *arg)
{
    NNSi_SndCaptureEndSleep();
}
