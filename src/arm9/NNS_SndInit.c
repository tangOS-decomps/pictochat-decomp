// decomp: module=unk_autoload_0 addr=0x0232e754 name=NNS_SndInit
#include "include/nns_snd.h"

void NNSi_SndBeginSleep(void *arg);
void NNSi_SndEndSleep(void *arg);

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
