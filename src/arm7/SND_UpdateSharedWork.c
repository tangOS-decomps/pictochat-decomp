// decomp: module=arm7 addr=0x022c9a54 name=SND_UpdateSharedWork
// flags: -O4,s
#include "include/snd_seq_player_arm7.h"

#pragma thumb on

void SND_UpdateSharedWork(void)
{
    u16 channelActiveFlag = 0;
    u16 channelCaptureFlag = 0;
    int ch;

    if (G_03805838 == NULL)
        return;
    for (ch = 0; ch < SND_CHANNEL_NUM; ch++) {
        if (SND_IsChannelActive(ch))
            channelActiveFlag |= 1 << ch;
    }
    if (SND_IsCaptureActive(0))
        channelCaptureFlag |= 1;
    if (SND_IsCaptureActive(1))
        channelCaptureFlag |= 2;
    G_03805838->channelStatus = channelActiveFlag;
    G_03805838->captureStatus = channelCaptureFlag;
}
