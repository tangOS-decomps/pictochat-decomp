// decomp: module=unk_autoload_0 addr=0x0232eaa8 name=NNSi_SndPlayerMain
#include "include/nns_snd.h"

#define SND_VOLUME_MIN (-32768)
#define SND_VOLUME_MAX 32767


void NNSi_SndPlayerMain(void)
{
    NNSSndSeqPlayer *next;
    u32 playerStatus = FUN_02337eb4();
    NNSSndSeqPlayer *seqPlayer = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&sPrioList, NULL);

    while (seqPlayer != NULL) {
        next = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&sPrioList, seqPlayer);

        if (!seqPlayer->activeFlag && FUN_02337ccc(seqPlayer->commandTag))
            seqPlayer->activeFlag = TRUE;

        if (seqPlayer->activeFlag && !(playerStatus & (1 << seqPlayer->playerNo))) {
            // The ARM7 finished the sequence on its own.
            NNSi_SndShutdownPlayer(seqPlayer);
        } else {
            int volume;
            int extDecibel, seqDecibel, playerDecibel, fadeDecibel;

            Wireless_IncrementSequenceNumber(&seqPlayer->fader);
            extDecibel = SND_CalcDecibelSquare(seqPlayer->extVolume);
            seqDecibel = SND_CalcDecibelSquare(seqPlayer->volume);
            playerDecibel = SND_CalcDecibelSquare(seqPlayer->player->volume);
            fadeDecibel = SND_CalcDecibelSquare(FUN_023305a8(&seqPlayer->fader) >> 8);
            volume = seqDecibel + extDecibel + playerDecibel + fadeDecibel;
            if (volume < SND_VOLUME_MIN)
                volume = SND_VOLUME_MIN;
            else if (volume > SND_VOLUME_MAX)
                volume = SND_VOLUME_MAX;

            if (volume != seqPlayer->outVolume) {
                FUN_02337710(seqPlayer->playerNo, volume);
                seqPlayer->outVolume = volume;
            }

            if (seqPlayer->status == NNS_SND_SEQ_PLAYER_STATUS_FADEOUT
                && Wireless_IsSequenceComplete(&seqPlayer->fader))
                NNSi_SndForceStopSeq(seqPlayer);

            if (seqPlayer->startFlag) {
                FUN_023376fc(seqPlayer->playerNo);
                seqPlayer->startFlag = FALSE;
            }
        }
        seqPlayer = next;
    }
}
