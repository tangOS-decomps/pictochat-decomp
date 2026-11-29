// decomp: module=unk_autoload_0 addr=0x0232eaa8 name=NNSi_SndPlayerMain
#include "include/nns_snd.h"

#define SND_VOLUME_MIN (-32768)
#define SND_VOLUME_MAX 32767


void NNSi_SndPlayerMain(void)
{
    NNSSndSeqPlayer *next;
    u32 playerStatus = SND_GetPlayerStatus();
    NNSSndSeqPlayer *seqPlayer = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&sPrioList, NULL);

    while (seqPlayer != NULL) {
        next = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&sPrioList, seqPlayer);

        if (!seqPlayer->activeFlag && SND_IsFinishedCommandTag(seqPlayer->commandTag))
            seqPlayer->activeFlag = TRUE;

        if (seqPlayer->activeFlag && !(playerStatus & (1 << seqPlayer->playerNo))) {
            // The ARM7 finished the sequence on its own.
            NNSi_SndShutdownPlayer(seqPlayer);
        } else {
            int volume;
            int extDecibel, seqDecibel, playerDecibel, fadeDecibel;

            NNSi_SndFaderUpdate(&seqPlayer->fader);
            extDecibel = SND_CalcDecibelSquare(seqPlayer->extVolume);
            seqDecibel = SND_CalcDecibelSquare(seqPlayer->volume);
            playerDecibel = SND_CalcDecibelSquare(seqPlayer->player->volume);
            fadeDecibel = SND_CalcDecibelSquare(NNSi_SndFaderGet(&seqPlayer->fader) >> 8);
            volume = seqDecibel + extDecibel + playerDecibel + fadeDecibel;
            if (volume < SND_VOLUME_MIN)
                volume = SND_VOLUME_MIN;
            else if (volume > SND_VOLUME_MAX)
                volume = SND_VOLUME_MAX;

            if (volume != seqPlayer->outVolume) {
                SND_SetPlayerVolume(seqPlayer->playerNo, volume);
                seqPlayer->outVolume = volume;
            }

            if (seqPlayer->status == NNS_SND_SEQ_PLAYER_STATUS_FADEOUT
                && NNSi_SndFaderIsFinished(&seqPlayer->fader))
                NNSi_SndForceStopSeq(seqPlayer);

            if (seqPlayer->startFlag) {
                SND_StartPreparedSeq(seqPlayer->playerNo);
                seqPlayer->startFlag = FALSE;
            }
        }
        seqPlayer = next;
    }
}
