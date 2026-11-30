#ifndef NITRO_SND_SND_H
#define NITRO_SND_SND_H

// NitroSDK snd: the sound library on both CPUs. The ARM9 side builds commands
// for the ARM7 sound driver; the ARM7 side is the driver itself. Data both
// sides share (banks, wave archives, commands, the shared work block) is in
// nitro/snd/common/. Prototypes follow the matched definitions in src/ or the
// real SDK signature; do not re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/nitro/snd/common/bank.h"
#include "include/nitro/snd/common/command.h"
#include "include/nitro/snd/common/alarm.h"
#include "include/nitro/snd/common/work.h"
#ifdef SDK_ARM7
#include "include/nitro/snd/common/exchannel.h"
#include "include/nitro/snd/common/seq.h"
#endif
#include "include/snd_util.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    SND_WAVE_FORMAT_PCM8 = 0,
    SND_WAVE_FORMAT_PCM16 = 1,
    SND_WAVE_FORMAT_ADPCM = 2,
    SND_WAVE_FORMAT_PSG = 3
};

enum {
    SND_CHANNEL_LOOP_MANUAL = 0,
    SND_CHANNEL_LOOP_REPEAT = 1,
    SND_CHANNEL_LOOP_1SHOT = 2
};

enum {
    SND_CAPTURE_FORMAT_PCM16 = 0,
    SND_CAPTURE_FORMAT_PCM8 = 1
};

// Both CPUs.
void SND_AlarmInit(void);
void SND_CommandInit(void);
void SNDi_LockMutex(void);
void SNDi_UnlockMutex(void);
void SNDi_SetPlayerParam(int playerNo, u32 offset, u32 data, int size);
void SNDi_SetTrackParam(int playerNo, u32 trackBitMask, u32 offset, u32 data, int size);
void SND_SetOutputSelector(int left, int right, int channel1, int channel3);
void SND_SetSurroundDecay(int decay);
void SND_LockChannel(u32 chBitMask, u32 flags);
void SND_UnlockChannel(u32 chBitMask, u32 flags);
void SND_StartPreparedSeq(int playerNo);
void SND_StopSeq(int playerNo);
void SND_SetTrackAllocatableChannel(int playerNo, u32 trackBitMask, u32 chBitMask);
void SND_InvalidateBank(const void *start, const void *end);
void SND_InvalidateWave(const void *start, const void *end);

// snd_util.c
#define SND_VOLUME_DB_MIN (-723)
u16 SND_CalcChannelVolume(int decibel);     // shift << 8 | volume

#ifdef SDK_ARM9
void SND_Init(void);

// snd_command.c
SNDCommand *SND_AllocCommand(u32 flags);
void SND_PushCommand(SNDCommand *command);
BOOL SND_FlushCommand(u32 flags);
const SNDCommand *SND_RecvCommandReply(u32 flags);
void SND_WaitForCommandProc(u32 commandTag);
u32 SND_GetCurrentCommandTag(void);
BOOL SND_IsFinishedCommandTag(u32 commandTag);
int SND_CountFreeCommand(void);
int SND_CountReservedCommand(void);
int SND_CountWaitingCommand(void);

// snd_alarm.c
void SNDi_IncAlarmId(int alarmNo);
u8 SNDi_SetAlarmHandler(int alarmNo, SNDAlarmHandler handler, void *arg);
void SNDi_CallAlarmHandler(int alarmNo);

// snd_interface.c: each builds one command for the ARM7.
void SND_PrepareSeq(int playerNo, const void *seqBase, u32 seqOffset, const void *bank);
void SND_SetPlayerVolume(int playerNo, int volume);
void SND_SetPlayerChannelPriority(int playerNo, int prio);
void SND_SetTrackPitch(int playerNo, u32 trackBitMask, int pitch);
void SND_SetTrackPan(int playerNo, u32 trackBitMask, int pan);
void SND_StartTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags);
void SND_StopTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags);
void SND_SetupChannelPcm(int chNo, int format, const void *dataAddr, int loop, int loopStart,
                         int dataLen, int volume, int shift, int timer, int pan);
void SND_SetupCapture(int capture, int format, void *buffer, u32 length, BOOL loopFlag,
                      int in, int out);
void SND_SetupAlarm(int alarmNo, u32 tick, u32 period, SNDAlarmHandler handler, void *arg);
void SND_SetChannelVolume(u32 chBitMask, int volume, int shift);

// snd_work.c: read back from the shared work block.
u32 SND_GetPlayerStatus(void);
u32 SND_GetChannelStatus(void);

static inline s16 SND_CalcDecibelSquare(int scale)
{
    return SNDi_DecibelSquareTable[scale];
}

#endif // SDK_ARM9

#ifdef SDK_ARM7
u16 SND_CalcRandom(void);
void SND_CreateThread(u32 prio);
void SND_Enable(void);
s8 SND_SinIdx(int index);
void SND_SeqInit(void);
void SND_StartSeq(int playerNo, const void *seqBase, u32 seqOffset, SNDBankData *bank);
void SND_SkipSeq(int playerNo, u32 tick);
void SND_PauseSeq(int playerNo, BOOL flag);
void SND_InvalidateSeq(const void *start, const void *end);
void SND_SetTrackMute(int playerNo, u32 trackBitMask, int muteMode);
void SND_SetPlayerLocalVariable(int playerNo, int varNo, s16 var);
void SND_SetPlayerGlobalVariable(int varNo, s16 var);
void SND_UpdateSharedWork(void);
void SND_StartIntervalTimer(void);
void SND_StopIntervalTimer(void);

// channel.c: the hardware channels.
int SND_IsCaptureActive(int capture);
int SND_IsChannelActive(int chNo);
void SND_SetChannelPan(int chNo, int pan);
void SND_SetChannelTimer(int chNo, int timer);
void SND_SetChannelVolume(int chNo, int volume, int shift);
void SND_SetMasterVolume(int volume);
void SND_SetupChannelNoise(int chNo, int volume, int shift, int timer, int pan);
void SND_SetupChannelPsg(int chNo, int duty, int volume, int shift, int timer, int pan);
void SND_SetupChannelPcm(int chNo, const void *dataAddr, int format, int loop, int loopStart,
                         int loopLen, int volume, int shift, int timer, int pan);
void SND_StopChannel(int chNo, u32 flags);
int SND_CalcSurroundDecay(int volume, int pan);    // CalcSurroundDecay (static in the SDK)

// exchannel.c and lfo.c
void SND_ExChannelInit(void);
void SND_UpdateExChannel(void);
SNDExChannel *SND_AllocExChannel(u32 chBitMask, int prio, BOOL strongRequest,
                                 SNDExChannelCallback callback, void *callbackData);
void SND_FreeExChannel(SNDExChannel *chp);
BOOL SND_StartExChannelPcm(SNDExChannel *chp, const SNDWaveParam *wave, const void *data,
                           s32 length);
BOOL SND_StartExChannelPsg(SNDExChannel *chp, int duty, s32 length);
BOOL SND_StartExChannelNoise(SNDExChannel *chp, s32 length);
void SND_ReleaseExChannel(SNDExChannel *chp);
BOOL SND_IsExChannelActive(SNDExChannel *chp);
void SND_SetExChannelAttack(SNDExChannel *chp, int attack);
void SND_SetExChannelDecay(SNDExChannel *chp, int decay);
void SND_SetExChannelSustain(SNDExChannel *chp, int sustain);
void SND_SetExChannelRelease(SNDExChannel *chp, int release);
void SND_InitLfoParam(SNDLfoParam *param);
void SND_StopUnlockedChannel(u32 chBitMask, u32 flags);
u32 SND_GetLockedChannel(u32 flags);
#endif // SDK_ARM7

#ifdef __cplusplus
}
#endif

#endif // NITRO_SND_SND_H
