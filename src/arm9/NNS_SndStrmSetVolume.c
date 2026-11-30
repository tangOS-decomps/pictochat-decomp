// decomp: module=unk_autoload_0 addr=0x0232ef38 name=NNS_SndStrmSetVolume
#include "include/nns_snd.h"
#include "include/nitro/snd/snd.h"
#include "include/nns_sndarc_strm.h"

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
