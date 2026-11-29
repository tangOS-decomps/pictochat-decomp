// decomp: module=unk_autoload_0 addr=0x0232f080 name=NNSi_SndCaptureMain
#include "include/nns_snd.h"


void NNSi_SndCaptureMain(void)
{
    NNSiSndCaptureInfo *info = &sCaptureInfo;
    NNSSndFader *fader;
    int volume;

    if (!info->active)
        return;
    if (info->type != NNS_SND_CAPTURE_TYPE_REVERB)
        return;

    fader = &info->fader;
    Wireless_IncrementSequenceNumber(fader);
    if (info->stopFlag && Wireless_IsSequenceComplete(fader)) {
        NNSi_SndCaptureStop();
        return;
    }

    volume = FUN_023305a8(fader) >> 8;
    if (volume != info->volume) {
        FUN_02337848(info->chBitMask, volume, 0);
        info->volume = volume;
    }
}
