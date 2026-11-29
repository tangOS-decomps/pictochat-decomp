#ifndef NITRO_SND_SND_H
#define NITRO_SND_SND_H

// NitroSDK snd/snd: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/snd_command.h"
#include "include/nns_sndarc.h"

#ifdef __cplusplus
extern "C" {
#endif

void SND_AlarmInit(void);
SNDCommand * SND_AllocCommand(u32 flags);
u16 SND_CalcRandom(void);
void SND_CommandInit(void);
void SND_CreateThread(u32 prio);
void SND_Enable(void);
void SND_ExChannelInit(void);
BOOL SND_FlushCommand(u32 flags);
u32 SND_GetChannelStatus(void);
const void * SND_GetWaveDataAddress(const SNDWaveArc *waveArc, int index);
void SND_InitLfoParam(u8 *object);
int SND_IsCaptureActive(int capture);
int SND_IsChannelActive(int chNo);
void SND_PushCommand(SNDCommand *command);
const SNDCommand *SND_RecvCommandReply(u32 flags);
void SND_ReleaseExChannel(char *p);
void SND_SeqInit(void);
void SND_SetChannelPan(int chNo, int pan);
void SND_SetChannelTimer(int chNo, int timer);
void SND_SetChannelVolume(int chNo, int volume, int shift);
void SND_SetExChannelAttack(int p, int n);
void SND_SetExChannelDecay(void *object, int value);
void SND_SetExChannelRelease(u8 *param_1, u32 param_2);
void SND_SetExChannelSustain(int param_1, u8 param_2);
void SND_SetMasterVolume(int volume);
void SND_SetOutputSelector(int left, int right, int channel1, int channel3);
void SND_SetupAlarm(int alarmNo, int tick, int period, int handler, int arg);
void SND_SetupChannelNoise(int chNo, int volume, int shift, int timer, int pan);
void SND_SetupChannelPsg(int chNo, int duty, int volume, int shift, int timer, int pan);
s8 SND_SinIdx(int index);
int SND_StartExChannelNoise(void *req, int arg);
int SND_StartExChannelPsg(void *req, int user, int arg);
void SND_StartIntervalTimer(void);
void SND_StopChannel(int index, u32 flags);
void SND_StopIntervalTimer(void);
void SND_UpdateExChannel(void);
void SND_UpdateSharedWork(void);
void SNDi_IncAlarmId(int alarmNo);
void SNDi_InitPXI(void);
void SNDi_LockMutex(void);
u8 SNDi_SetAlarmHandler(int alarmNo, SNDAlarmHandler handler, void *arg);
void SNDi_SetPlayerParam(int playerNo, int offset, int data, int size);
void SNDi_SetTrackParam(int playerNo, int trackBitMask, int offset, int data, int size);
void SNDi_UnlockMutex(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_SND_SND_H
