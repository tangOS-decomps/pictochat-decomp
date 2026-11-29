// decomp: module=unk_autoload_0 addr=0x0232e754 name=NNS_SndInit
#include "include/nns_snd.h"

void NNS_SndInit(void)
{
    if (sSndMain.initialized)
        return;
    sSndMain.initialized = TRUE;

    FUN_02337958();

    sSndMain.preSleepCallback.callback = FUN_0232e7d4;
    sSndMain.preSleepCallback.arg = NULL;
    sSndMain.postSleepCallback.callback = FUN_0232e7fc;
    sSndMain.postSleepCallback.arg = NULL;
    FUN_0233984c(&sSndMain.preSleepCallback);
    FUN_02339864(&sSndMain.postSleepCallback);

    NNSi_SndInitResourceMgr();
    NNSi_SndCaptureInit();
    NNSi_SndPlayerInit();

    sSndMain.masterPan = -1;
    sSndMain.surroundDecayFlag = 1;
}
