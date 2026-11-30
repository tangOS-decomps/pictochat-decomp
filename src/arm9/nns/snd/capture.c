// flags: -O4,p
#include "include/nns_snd.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/snd_effect.h"
#include "include/nitro/snd/snd.h"
#include "include/nitro/os/message.h"

BOOL NNS_SndCaptureStartEffect(void *buffer, u32 bufSize, int format, int sampleRate, int numBlocks,
                               NNSSndCaptureCallback callback, void *arg)
{
    NNS_SndCaptureStopEffect();

    if (sCaptureInfo.active)
        return FALSE;

    MIi_CpuClear32(0, buffer, bufSize);
    DC_FlushRange(buffer, bufSize);

    return NNSi_SndCaptureStart(NNS_SND_CAPTURE_TYPE_EFFECT, buffer, (u8 *)buffer + bufSize / 2,
                                bufSize / 2, format, 0, 0, 1, sampleRate, 127, 0, 127,
                                numBlocks, callback, arg);
}

void NNS_SndCaptureStopEffect(void)
{
    if (sCaptureInfo.active && sCaptureInfo.type == NNS_SND_CAPTURE_TYPE_EFFECT)
        NNSi_SndCaptureStop();
}

void NNSi_SndCaptureInit(void)
{
    sCaptureThread.active = FALSE;
    sCaptureInfo.active = FALSE;
}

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

BOOL NNSi_SndCaptureStart(int type, void *bufL, void *bufR, u32 bufSize, int format, int capIn,
                  int capOut, BOOL repeat, int sampleRate, int volume, int panL, int panR,
                  int numBlocks, NNSSndCaptureCallback callback, void *arg)
{
    u32 lockChannel = 0;
    u32 chBitMask = 0;
    u32 capBitMask = 0;
    int alarmNo = -1;
    NNSiSndCaptureInfo *info = &sCaptureInfo;
    BOOL pcm8;
    int timer;
    u32 period;
    u32 offset;
    int unit;
    int waveFormat;
    int capFormat;
    u32 len;

    DC_FlushRange(bufL, bufSize);
    DC_FlushRange(bufR, bufSize);

    pcm8 = (format == NNS_SND_CAPTURE_FORMAT_PCM8) ? TRUE : FALSE;

    timer = 16756991 / sampleRate;

    if (callback != NULL) {
        len = bufSize;
        if (!pcm8)
            len >>= 1;
        timer = (timer + 0x10) & ~0x1f;
        unit = timer >> 5;
        period = len / numBlocks * unit;
        offset = 32;
        if (!pcm8)
            offset >>= 1;
        offset *= unit;
    }

    waveFormat = pcm8 ? SND_WAVE_FORMAT_PCM8 : SND_WAVE_FORMAT_PCM16;
    capFormat = pcm8 ? SND_CAPTURE_FORMAT_PCM8 : SND_CAPTURE_FORMAT_PCM16;

    lockChannel |= (1 << 1) | (1 << 3);
    capBitMask |= (1 << 0) | (1 << 1);
    if (type != 2)
        chBitMask = lockChannel;

    if (callback != NULL) {
        alarmNo = NNSi_SndAllocAlarm();
        if (alarmNo < 0)
            return FALSE;
    }

    if (!NNSi_SndAllocCapture(capBitMask)) {
        if (alarmNo >= 0)
            NNSi_SndFreeAlarm(alarmNo);
        return FALSE;
    }

    if (!NNS_SndLockChannel(lockChannel)) {
        if (alarmNo >= 0)
            NNSi_SndFreeAlarm(alarmNo);
        NNSi_SndFreeCapture(capBitMask);
        return FALSE;
    }

    SND_SetupChannelPcm(1, waveFormat, bufL, repeat ? SND_CHANNEL_LOOP_REPEAT : SND_CHANNEL_LOOP_1SHOT, 0, bufSize >> 2, volume, 0, timer, panL);
    SND_SetupCapture(0, capFormat, bufL, bufSize >> 2, repeat, capIn, capOut);
    SND_SetupChannelPcm(3, waveFormat, bufR, repeat ? SND_CHANNEL_LOOP_REPEAT : SND_CHANNEL_LOOP_1SHOT, 0, bufSize >> 2, volume, 0, timer, panR);
    SND_SetupCapture(1, capFormat, bufR, bufSize >> 2, repeat, capIn, capOut);

    if (alarmNo >= 0)
        SND_SetupAlarm(alarmNo, period + offset, period, NNSi_SndCaptureAlarmCallback, info);

    if (type == NNS_SND_CAPTURE_TYPE_EFFECT)
        SND_SetOutputSelector(1, 2, 1, 1);

    SND_StartTimer(chBitMask, capBitMask, alarmNo >= 0 ? 1 << alarmNo : 0, 0);

    info->active = TRUE;
    info->type = type;
    info->lockChannel = lockChannel;
    info->chBitMask = chBitMask;
    info->capBitMask = capBitMask;
    info->alarmNo = alarmNo;
    info->format = format;
    info->bufferL = bufL;
    info->bufferR = bufR;
    info->bufSize = bufSize;
    info->blockSize = bufSize / numBlocks;
    info->blockIndex = 0;
    info->numBlocks = numBlocks;
    info->callback = callback;
    info->callbackArg = arg;
    info->volume = volume;
    NNSi_SndFaderInit(&info->fader);
    NNSi_SndFaderSet(&info->fader, volume << 8, 1);
    info->stopFlag = FALSE;

    return TRUE;
}

void NNSi_SndCaptureStop(void)
{
    NNSiSndCaptureInfo *info = &sCaptureInfo;
    BOOL hasAlarm;

    if (!info->active)
        return;

    hasAlarm = info->alarmNo >= 0;
    SND_StopTimer(info->chBitMask, info->capBitMask, hasAlarm ? 1 << info->alarmNo : 0, 0);

    if (hasAlarm) {
        u32 commandTag = SND_GetCurrentCommandTag();

        SND_FlushCommand(SND_COMMAND_BLOCK);
        SND_WaitForCommandProc(commandTag);
        // Drop callbacks still queued for the effect thread.
        while (OS_ReceiveMessage(&sCaptureMesgQ, NULL, 0)) {
        }
    }

    if (info->capBitMask != 0)
        NNSi_SndFreeCapture(info->capBitMask);
    if (info->lockChannel != 0)
        NNS_SndUnlockChannel(info->lockChannel);
    if (hasAlarm)
        NNSi_SndFreeAlarm(info->alarmNo);
    if (info->type == NNS_SND_CAPTURE_TYPE_EFFECT)
        SND_SetOutputSelector(0, 0, 0, 0);

    info->active = FALSE;
}

// Run from the sound pre-sleep callback: halt the capture timers and wait for
// the ARM7.
void NNSi_SndCaptureBeginSleep(void)
{
    NNSiSndCaptureInfo *info = &sCaptureInfo;
    u32 commandTag;

    if (!info->active)
        return;

    SND_StopTimer(info->chBitMask, info->capBitMask, info->alarmNo >= 0 ? 1 << info->alarmNo : 0, 0);
    commandTag = SND_GetCurrentCommandTag();
    SND_FlushCommand(SND_COMMAND_BLOCK);
    SND_WaitForCommandProc(commandTag);
}

void NNSi_SndCaptureEndSleep(void)
{
    NNSiSndCaptureInfo *info = &sCaptureInfo;

    if (!info->active)
        return;

    // Restart capture from a clean buffer.
    info->blockIndex = 0;
    MIi_CpuClear32(0, info->bufferL, info->bufSize);
    MIi_CpuClear32(0, info->bufferR, info->bufSize);
    DC_FlushRange(info->bufferL, info->bufSize);
    DC_FlushRange(info->bufferR, info->bufSize);
    SND_StartTimer(info->chBitMask, info->capBitMask,
                 info->alarmNo >= 0 ? 1 << info->alarmNo : 0, 0);
}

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
        OS_SendMessage(&sCaptureMesgQ, msg, 0);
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
