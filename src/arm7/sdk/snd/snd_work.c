// flags: -O4,s
#include "include/snd_seq_player_arm7.h"

#pragma push
#pragma thumb on

void SND_SetPlayerLocalVariable(int playerNo, int varNo, s16 var)
{
    G_03805838->player[playerNo].variable[varNo] = var;
}
#pragma pop

#pragma push
#pragma thumb on

void SND_SetPlayerGlobalVariable(int varNo, s16 var)
{
    G_03805838->globalVariable[varNo] = var;
}
#pragma pop

#pragma push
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
#pragma pop
