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

// Volume ramp: value goes from origin to target over frame steps (in 1/256).
typedef struct NNSSndFader {
    int origin;
    int target;
    int counter;
    int frame;
} NNSSndFader;

typedef struct NNSSndSeqPlayer NNSSndSeqPlayer;
struct NNSiSndPlayer;

typedef struct NNSSndHandle {
    NNSSndSeqPlayer *player;
} NNSSndHandle;

// A block reserved for one player number; a sequence playing under that number
// borrows it for its data.
// Sound heap (snd heap.c); the layout is in include/nns_sndheap.h.
typedef struct NNSSndHeap *NNSSndHeapHandle;
typedef void (*NNSSndHeapDisposeCallback)(void *mem, u32 size, u32 data1, u32 data2);

NNSSndHeapHandle NNS_SndHeapCreate(void *startAddress, u32 size);
void NNS_SndHeapDestroy(NNSSndHeapHandle heap);
BOOL NNS_SndPlayerCreateHeap(int playerNo, NNSSndHeapHandle heap, u32 size);
void NNS_SndHeapClear(NNSSndHeapHandle heap);
void *NNS_SndHeapAlloc(NNSSndHeapHandle heap, u32 size, NNSSndHeapDisposeCallback callback,
                   u32 data1, u32 data2);

typedef struct NNSSndPlayerHeap {
    NNSFndLink link;                // 0x00: in NNSiSndPlayer.heapList
    NNSSndHeapHandle handle;        // 0x08: sound heap inside the block
    NNSSndSeqPlayer *player;        // 0x0c: borrower
    int playerNo;                   // 0x10
} NNSSndPlayerHeap;

enum {
    NNS_SND_SEQ_PLAYER_STATUS_FREE = 0,
    NNS_SND_SEQ_PLAYER_STATUS_PLAY = 1,
    NNS_SND_SEQ_PLAYER_STATUS_FADEOUT = 2
};

struct NNSSndSeqPlayer {
    NNSSndHandle *handle;           // 0x00
    struct NNSiSndPlayer *player;   // 0x04
    NNSSndPlayerHeap *heap;         // 0x08
    NNSFndLink playerLink;          // 0x0c: in NNSiSndPlayer.playerList
    NNSFndLink prioLink;            // 0x14: in the priority list or the free list
    NNSSndFader fader;              // 0x1c
    u8 status;                      // 0x2c
    u8 activeFlag;                  // 0x2d: the ARM7 has picked the sequence up
    u8 pauseFlag;                   // 0x2e
    u8 startFlag;                   // 0x2f: prepared, start it next frame
    u32 commandTag;                 // 0x30: SND command tag when started
    u16 unk_34;
    u16 unk_36;
    u16 unk_38;
    u16 unk_3a;
    u8 playerNo;                    // 0x3c: SND sequence player number
    u8 prio;                        // 0x3d
    s16 outVolume;                  // 0x3e: last volume sent to the ARM7
    u8 volume;                      // 0x40
    u8 extVolume;                   // 0x41
    u8 unk_42[2];
};

#define NNS_SND_SEQ_PLAYER_NUM 16

extern NNSFndList G_023be56c;
#define sFreeList G_023be56c
extern NNSFndList G_023be578;
#define sPrioList G_023be578
extern NNSSndSeqPlayer G_023be584[NNS_SND_SEQ_PLAYER_NUM];
#define sSeqPlayer G_023be584

// snd player.c entry points the sound archive player uses.
NNSSndSeqPlayer *NNSi_SndPlayerAllocSeqPlayer(NNSSndHandle *handle, int playerNo, int prio);
NNSSndHeapHandle NNSi_SndAllocPlayerHeap(int playerNo, NNSSndSeqPlayer *seqPlayer);
void NNSi_SndPlayerFreeSeqPlayer(NNSSndSeqPlayer *seqPlayer);      // NNSi_SndPlayerFreeSeqPlayer (no symbol row)
void NNSi_SndPlayerStartSeq(NNSSndSeqPlayer *seqPlayer, const void *seqBase, u32 seqOffset,
                            const void *bank);
void NNS_SndPlayerSetVolume(NNSSndHandle *handle, int volume);
void NNS_SndPlayerSetChannelPriority(NNSSndHandle *handle, int prio);
void NNSi_SndPlayerSetSeqArcNo(NNSSndHandle *handle, int seqArcNo, int index);

// snd fader.c: a linear ramp from origin to target over frame updates.
void NNSi_SndFaderInit(NNSSndFader *fader);
void NNSi_SndFaderSet(NNSSndFader *fader, int target, int frame);
int NNSi_SndFaderGet(const NNSSndFader *fader);
void NNSi_SndFaderUpdate(NNSSndFader *fader);
BOOL NNSi_SndFaderIsFinished(const NNSSndFader *fader);
u32 SND_GetPlayerStatus(void);                                      // SND_GetPlayerStatus
BOOL SND_IsFinishedCommandTag(u32 commandTag);                           // SND_IsFinishedCommandTag
void SND_StartPreparedSeq(int playerNo);                             // SND_StartPreparedSeq
extern const s16 G_0233a354[];                               // SND decibel table, 0..127 -> 1/10 dB

static inline s16 SND_CalcDecibelSquare(int scale)
{
    return G_0233a354[scale];
}

void SND_PrepareSeq(int playerNo, const void *seqBase, u32 seqOffset, const void *bank);  // SND_PrepareSeq
void SND_SetTrackAllocatableChannel(int playerNo, u32 trackBitMask, u32 chBitMask);  // SND_SetTrackAllocatableChannel
u32 SND_GetCurrentCommandTag(void);                                      // SND_GetCurrentCommandTag
void SND_SetPlayerVolume(int playerNo, int volume);                 // SND_SetPlayerVolume
void SND_StopSeq(int playerNo);                             // SND_StopSeq

#define SND_VOLUME_DB_MIN (-723)

void NNSi_SndForceStopSeq(NNSSndSeqPlayer *seqPlayer);
void NNSi_SndShutdownPlayer(NNSSndSeqPlayer *seqPlayer);
void NNSi_SndSetPlayerPriority(NNSSndSeqPlayer *seqPlayer, int prio);
void NNSi_SndInsertPlayerList(struct NNSiSndPlayer *player, NNSSndSeqPlayer *seqPlayer);
void NNSi_SndInsertPrioList(NNSSndSeqPlayer *seqPlayer);
void NNSi_SndInitPlayer(NNSSndSeqPlayer *seqPlayer);

static inline BOOL NNS_SndHandleIsValid(const NNSSndHandle *handle)
{
    return handle->player != NULL;
}

void NNSi_SndStopSeq(NNSSndSeqPlayer *seqPlayer, int fadeFrame);
void NNS_SndHandleReleaseSeq(NNSSndHandle *handle);
NNSSndSeqPlayer *NNSi_SndAllocSeqPlayer(int prio);
void NNSi_SndPlayerHeapDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);
void SND_SetPlayerChannelPriority(int playerNo, int prio);                           // SND_SetPlayerChannelPriority
void SND_SetTrackPitch(int playerNo, u32 trackBitMask, int pitch);        // SND_SetTrackPitch
void SND_SetTrackPan(int playerNo, u32 trackBitMask, int pan);          // SND_SetTrackPan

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
    int activeFlag : 1;                     // 0x2c
    int startFlag : 1;
    int unk_2c_2 : 30;
    u8 unk_30[0x14];
    int volume;                             // 0x44
    int alarmNo;                            // 0x48
    u32 chBitFlag;                          // 0x4c: channels locked for the stream
    int numChannels;                        // 0x50
    u8 chNo[16];                            // 0x54
} NNSSndStrm;

// Per hardware channel settings a stream adds to its own volume.
typedef struct NNSiSndStrmChannel {
    u32 unk_00;
    int volume;                             // 0x04: in 1/10 dB
} NNSiSndStrmChannel;

extern NNSFndList G_023bee48;
#define sStrmList G_023bee48
extern NNSiSndStrmChannel G_023bee54[16];
#define sStrmChannel G_023bee54

void SND_StartTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags);   // SND_StartTimer
void SND_StopTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags);   // SND_StopTimer
void PM_DeletePreSleepCallback(PMSleepCallbackInfo *info);       // PM_DeletePreSleepCallback
void PM_DeletePostSleepCallback(PMSleepCallbackInfo *info);       // PM_DeletePostSleepCallback
void SND_WaitForCommandProc(u32 commandTag);                  // SND_WaitForCommandProc
int SND_CalcChannelVolume(int decibel);                      // SND_CalcChannelVolume: shift << 8 | volume
void SND_SetChannelVolume(u32 chBitMask, int volume, int shift);   // SND_SetChannelVolume

#define SND_COMMAND_BLOCK 1

void NNSi_SndStrmForceStop(NNSSndStrm *stream);
void NNSi_SndStrmShutdown(NNSSndStrm *stream);

// snd capture.c: one capture at a time, either reverb (volume faded here)
// or an effect that feeds captured blocks to a callback.
enum {
    NNS_SND_CAPTURE_TYPE_REVERB = 0,
    NNS_SND_CAPTURE_TYPE_EFFECT = 1,
    NNS_SND_CAPTURE_TYPE_SAMPLING = 2
};

enum {
    NNS_SND_CAPTURE_FORMAT_PCM16 = 0,
    NNS_SND_CAPTURE_FORMAT_PCM8 = 1
};

typedef void (*NNSSndCaptureCallback)(void *bufferL, void *bufferR, u32 len, int format, void *arg);

typedef struct NNSiSndCaptureInfo {
    BOOL active;                    // 0x00
    int type;                       // 0x04
    int format;                     // 0x08
    void *bufferL;                  // 0x0c
    void *bufferR;                  // 0x10
    u32 bufSize;                    // 0x14
    u32 blockSize;                  // 0x18
    int blockIndex;                 // 0x1c
    u32 lockChannel;                // 0x20: channels locked for playback of the capture
    u32 chBitMask;                  // 0x24
    u32 capBitMask;                 // 0x28
    int alarmNo;                    // 0x2c: -1 when no alarm is used
    int numBlocks;                  // 0x30
    NNSSndCaptureCallback callback; // 0x34
    void *callbackArg;              // 0x38
    NNSSndFader fader;              // 0x3c
    BOOL stopFlag;                  // 0x4c: stop when the fade ends
    int volume;                     // 0x50: last volume sent
} NNSiSndCaptureInfo;

extern NNSiSndCaptureInfo G_023bef1c;
#define sCaptureInfo G_023bef1c

typedef struct NNSiSndCaptureThreadWork {
    BOOL active;                    // 0x00
    int nextSlot;                   // 0x04
} NNSiSndCaptureThreadWork;

extern NNSiSndCaptureThreadWork G_023beed4;
#define sCaptureThread G_023beed4
extern u8 G_023beedc[];             // OSMessageQueue for the effect callbacks
#define sCaptureMesgQ G_023beedc

void NNSi_SndCaptureStop(void);
void NNS_SndCaptureStopEffect(void);
BOOL NNSi_SndCaptureStart(int type, void *bufL, void *bufR, u32 bufSize, int format, int capIn,
                  int capOut, BOOL repeat, int sampleRate, int volume, int panL, int panR,
                  int numBlocks, NNSSndCaptureCallback callback, void *arg);  // StartCapture
void DC_FlushRange(void *start, u32 size);

int OS_ReceiveMessage(void *mq, void **msg, int flags);
void SND_SetOutputSelector(int left, int right, int ch1, int ch3);  // SND_SetOutputSelector

extern NNSiSndMainWork G_023be530;
#define sSndMain G_023be530

// SDK and NNS calls not matched yet.
void SND_Init(void);                                    // SND_Init
void PM_PrependPreSleepCallback(PMSleepCallbackInfo *info);               // PM_AppendPreSleepCallback
void PM_AppendPostSleepCallback(PMSleepCallbackInfo *info);               // PM_AppendPostSleepCallback
void NNSi_SndBeginSleep(void *arg);                               // BeginSleep (no symbol row)
void NNSi_SndEndSleep(void *arg);                               // EndSleep (no symbol row)
void NNSi_SndInitResourceMgr(void);
void NNS_SndPlayerSetPlayableSeqCount(int playerNo, int seqCount);
void NNS_SndPlayerSetAllocatableChannel(int playerNo, u32 chBitFlag);
BOOL NNS_SndLockChannel(u32 chBitFlag);
void NNS_SndUnlockChannel(u32 chBitFlag);
BOOL NNSi_SndAllocCapture(u32 captureBitFlag);
void NNSi_SndFreeCapture(u32 captureBitFlag);
int NNSi_SndAllocAlarm(void);
void NNSi_SndFreeAlarm(int alarmNo);
void NNSi_SndCaptureInit(void);
void NNSi_SndPlayerInit(void);                                    // NNSi_SndPlayerInit
void *SND_RecvCommandReply(int flags);                              // SND_RecvCommandReply
int SND_FlushCommand(int flags);                                // SND_FlushCommand
void NNSi_SndPlayerMain(void);                                    // NNSi_SndPlayerMain
void NNSi_SndCaptureMain(void);
void NNSi_SndArcStrmMain(void);                                    // NNSi_SndArcStrmMain

void SND_LockChannel(u32 chBitFlag, u32 flags);              // SND_LockChannel
void SND_UnlockChannel(u32 chBitFlag, u32 flags);              // SND_UnlockChannel

#define SND_COMMAND_NOBLOCK 0

#ifdef __cplusplus
}
#endif

#endif // NNS_SND_H
