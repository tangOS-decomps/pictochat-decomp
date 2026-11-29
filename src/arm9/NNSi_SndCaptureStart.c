// decomp: module=unk_autoload_0 addr=0x0232f0d0 name=NNSi_SndCaptureStart
#include "include/nns_snd.h"

void SND_SetupChannelPcm(int chNo, int format, void *data, int loop, int loopStart, int loopLen,
                  int volume, int shift, int timer, int pan);    // SND_SetupChannelPcm
void SND_SetupCapture(int capture, int format, void *buffer, u32 length, BOOL repeat,
                  int in, int out);                               // SND_SetupCapture
void SND_SetupAlarm(int alarmNo, u32 tick, u32 period, void (*callback)(void *), void *arg);  // SND_SetupAlarm
enum { SND_WAVE_FORMAT_PCM8 = 0, SND_WAVE_FORMAT_PCM16 = 1 };
enum { SND_CAPTURE_FORMAT_PCM16 = 0, SND_CAPTURE_FORMAT_PCM8 = 1 };

void NNSi_SndCaptureAlarmCallback(void *arg);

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

    SND_SetupChannelPcm(1, waveFormat, bufL, repeat ? 1 : 2, 0, bufSize >> 2, volume, 0, timer, panL);
    SND_SetupCapture(0, capFormat, bufL, bufSize >> 2, repeat, capIn, capOut);
    SND_SetupChannelPcm(3, waveFormat, bufR, repeat ? 1 : 2, 0, bufSize >> 2, volume, 0, timer, panR);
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
