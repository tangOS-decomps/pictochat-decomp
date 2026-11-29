// decomp: module=arm7 addr=0x022c9a54 name=SND_UpdateSharedWork
// flags: -O4,s

#pragma thumb on

typedef struct SNDSharedWorkStatus {
    unsigned int finishCommandTag;      /* +0x00 */
    unsigned int playerStatus;          /* +0x04 */
    unsigned short channelStatus;       /* +0x08 */
    unsigned short captureStatus;       /* +0x0a */
} SNDSharedWorkStatus;

extern SNDSharedWorkStatus *G_03805838;
extern int SND_IsChannelActive(int chNo);
extern int SND_IsCaptureActive(int capture);

void SND_UpdateSharedWork(void)
{
    unsigned short channelActiveFlag = 0;
    unsigned short channelCaptureFlag = 0;
    int ch;

    if (G_03805838 == 0)
        return;
    for (ch = 0; ch < 16; ch++) {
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
