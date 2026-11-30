// decomp: module=unk_autoload_0 addr=0x0232f080 name=NNSi_SndCaptureMain
#include "include/nns_snd.h"
#include "include/nitro/snd/snd.h"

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
    NNSi_SndFaderUpdate(fader);
    if (info->stopFlag && NNSi_SndFaderIsFinished(fader)) {
        NNSi_SndCaptureStop();
        return;
    }

    volume = NNSi_SndFaderGet(fader) >> 8;
    if (volume != info->volume) {
        SND_SetChannelVolume(info->chBitMask, volume, 0);
        info->volume = volume;
    }
}
