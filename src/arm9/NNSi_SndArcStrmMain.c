// decomp: module=unk_autoload_0 addr=0x0232ff20 name=NNSi_SndArcStrmMain
#pragma thumb on
#include "include/nns_sndarc_strm.h"

// Per-frame stream update: starts requested streams, applies volume and fades,
// stops players whose fade-out finished.
void NNSi_SndArcStrmMain(void)
{
    NNSSndArcStrmPlayer *player = sStrmPlayer;
    int volume;
    int volDecibel, fadeDecibel, strmDecibel;
    int i;

    for (i = 0; i < NNS_SND_ARC_STRM_PLAYER_NUM; i++, player++) {
        if (!player->activeFlag)
            continue;

        if (player->unk_11c == NULL) {
            NNSi_SndArcStrmStopPlayer(player);
            continue;
        }

        if (player->startReqFlag && player->unk_120 != NULL) {
            NNS_SndStrmStart(&player->strm);
            player->playFlag = TRUE;
            player->startReqFlag = FALSE;
        }

        if (!player->playFlag)
            continue;

        NNSi_SndFaderUpdate(&player->fader);

        volDecibel = SND_CalcDecibelSquare(player->volume);
        fadeDecibel = SND_CalcDecibelSquare(NNSi_SndFaderGet(&player->fader) >> 8);
        strmDecibel = SND_CalcDecibelSquare(player->unk_160);
        volume = fadeDecibel + volDecibel + strmDecibel;
        if (volume != player->curVolume) {
            NNS_SndStrmSetVolume(&player->strm, volume);
            player->curVolume = volume;
        }

        if (player->stopOnFadeFlag && NNSi_SndFaderIsFinished(&player->fader))
            NNSi_SndArcStrmStopPlayer(player);
    }
}
