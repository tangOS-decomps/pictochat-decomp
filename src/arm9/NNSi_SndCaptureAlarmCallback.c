// decomp: module=unk_autoload_0 addr=0x0232f424 name=NNSi_SndCaptureAlarmCallback
#include "include/nns_snd.h"

#define CAPTURE_MESSAGE_NUM 8

// One captured block handed to the effect thread.
typedef struct CaptureBlockMessage {
    NNSiSndCaptureInfo *info;   // 0x00
    u32 len;                    // 0x04
    u32 offset;                 // 0x08
    void *bufferL;              // 0x0c
    void *bufferR;              // 0x10
} CaptureBlockMessage;

extern CaptureBlockMessage G_023bef70[CAPTURE_MESSAGE_NUM];

int OS_SendMessage(void *mq, void *msg, s32 flags);
void DC_InvalidateRange(void *start, u32 size);

// Alarm handler, runs once per finished capture block.
void NNSi_SndCaptureAlarmCallback(void *arg)
{
    NNSiSndCaptureInfo *info = (NNSiSndCaptureInfo *)arg;
    u32 len = info->blockSize;
    u32 offset = len * info->blockIndex;
    void *bufferL = (u8 *)info->bufferL + offset;
    void *bufferR = (u8 *)info->bufferR + offset;

    if (sCaptureThread.active) {
        // Hand the block to the effect thread.
        CaptureBlockMessage *msg = &G_023bef70[sCaptureThread.nextSlot];
        msg->info = info;
        msg->len = len;
        msg->offset = offset;
        msg->bufferL = bufferL;
        msg->bufferR = bufferR;
        OS_SendMessage(sCaptureMesgQ, msg, 0);
        if (++sCaptureThread.nextSlot >= CAPTURE_MESSAGE_NUM)
            sCaptureThread.nextSlot = 0;
    } else {
        DC_InvalidateRange(bufferL, len);
        DC_InvalidateRange(bufferR, len);
        info->callback(bufferL, bufferR, len, info->format, info->callbackArg);
    }

    if (++info->blockIndex >= info->numBlocks)
        info->blockIndex = 0;
}
