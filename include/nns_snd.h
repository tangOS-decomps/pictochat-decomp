#ifndef NNS_SND_H
#define NNS_SND_H

// NitroSystem sound library (NNS_Snd): the frame driver over the SDK's SND_
// command interface, sound players, capture and streaming.

#include "include/nds/types.h"
#include "include/nns_fnd.h"

#ifndef NULL
#define NULL 0
#endif
#ifndef NNS_BOOL_DEFINED
#define NNS_BOOL_DEFINED
typedef int BOOL;
#endif
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*PMSleepCallback)(void *arg);

typedef struct PMSleepCallbackInfo {
    PMSleepCallback callback;
    void *arg;
    struct PMSleepCallbackInfo *next;
    u32 unk_0c;
} PMSleepCallbackInfo;

// File-scope state of snd main.c, laid out as the linker placed it.
typedef struct NNSiSndMainWork {
    s8 masterPan;                       // 0x00
    u8 unk_01[3];
    int surroundDecayFlag;              // 0x04
    u32 unk_08;
    int initialized;                    // 0x0c
    PMSleepCallbackInfo preSleepCallback;   // 0x10
    PMSleepCallbackInfo postSleepCallback;  // 0x20
} NNSiSndMainWork;

// File-scope state of snd resource.c: hardware resources handed out by bit.
typedef struct NNSiSndResourceWork {
    u32 allocCapture;       // 0x00
    u32 allocAlarm;         // 0x04: 8 SND alarms
    u32 lockChannel;        // 0x08: channels locked away from the sequencer
} NNSiSndResourceWork;

extern NNSiSndResourceWork G_023be560;
#define sSndResource G_023be560

#define SND_ALARM_NUM 8

// Per player-number settings and lists, snd player.c sPlayer[].
typedef struct NNSiSndPlayer {
    NNSFndList playerList;      // 0x00: sequence players running under this number
    NNSFndList heapList;        // 0x0c: player heaps reserved for this number
    u32 playableSeqCount;       // 0x18
    u32 allocChBitFlag;         // 0x1c
    u8 volume;                  // 0x20
    u8 unk_21[3];
} NNSiSndPlayer;

#define NNS_SND_PLAYER_NUM 32

extern NNSiSndPlayer G_023be9c4[];
#define sPlayer G_023be9c4

// Stream player state (snd strm.c). Only the fields this lane's code touches
// are named.
typedef struct NNSSndStrm {
    u8 unk_00[8];
    PMSleepCallbackInfo preSleepCallback;   // 0x08
    PMSleepCallbackInfo postSleepCallback;  // 0x18
    u32 unk_28;
    u32 activeFlag : 1;                     // 0x2c
    u32 startFlag : 1;
    u32 unk_2c_2 : 30;
    u8 unk_30[0x18];
    int alarmNo;                            // 0x48
    u32 chBitFlag;                          // 0x4c: channels locked for the stream
    int numChannels;                        // 0x50
} NNSSndStrm;

extern NNSiSndMainWork G_023be530;
#define sSndMain G_023be530

// SDK and NNS calls not matched yet.
void FUN_02337958(void);                                    // SND_Init
void FUN_0233984c(PMSleepCallbackInfo *info);               // PM_AppendPreSleepCallback
void FUN_02339864(PMSleepCallbackInfo *info);               // PM_AppendPostSleepCallback
void FUN_0232e7d4(void *arg);                               // BeginSleep (no symbol row)
void FUN_0232e7fc(void *arg);                               // EndSleep (no symbol row)
void NNSi_SndInitResourceMgr(void);
void NNS_SndPlayerSetPlayableSeqCount(int playerNo, int seqCount);
void NNS_SndPlayerSetAllocatableChannel(int playerNo, u32 chBitFlag);
BOOL NNS_SndLockChannel(u32 chBitFlag);
void NNS_SndUnlockChannel(u32 chBitFlag);
BOOL NNSi_SndAllocCapture(u32 captureBitFlag);
void NNSi_SndFreeCapture(u32 captureBitFlag);
int NNSi_SndAllocAlarm(void);
void NNSi_SndFreeAlarm(int alarmNo);
void FUN_0232f06c(void);                                    // NNSi_SndCaptureInit
void FUN_0232ea30(void);                                    // NNSi_SndPlayerInit
void *FUN_02337a28(int flags);                              // SND_RecvCommandReply
int FUN_02337b54(int flags);                                // SND_FlushCommand
void FUN_0232eaa8(void);                                    // NNSi_SndPlayerMain
void FUN_0232f080(void);                                    // NNSi_SndCaptureMain
void FUN_0232ff20(void);                                    // NNSi_SndArcStrmMain

void FUN_02337818(u32 chBitFlag, u32 flags);              // SND_LockChannel
void FUN_02337830(u32 chBitFlag, u32 flags);              // SND_UnlockChannel

#define SND_COMMAND_NOBLOCK 0

#ifdef __cplusplus
}
#endif

#endif // NNS_SND_H
