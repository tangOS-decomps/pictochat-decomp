#ifndef NNS_SND_H
#define NNS_SND_H

// NitroSystem sound library (NNS_Snd): the frame driver over the SDK's SND_
// command interface, sound players, capture and streaming.

#include "include/nds/types.h"

#ifndef NULL
#define NULL 0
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

extern NNSiSndMainWork G_023be530;
#define sSndMain G_023be530

// SDK and NNS calls not matched yet.
void FUN_02337958(void);                                    // SND_Init
void FUN_0233984c(PMSleepCallbackInfo *info);               // PM_AppendPreSleepCallback
void FUN_02339864(PMSleepCallbackInfo *info);               // PM_AppendPostSleepCallback
void FUN_0232e7d4(void *arg);                               // BeginSleep (no symbol row)
void FUN_0232e7fc(void *arg);                               // EndSleep (no symbol row)
void FUN_0232e8b8(void);                                    // NNSi_SndInitResourceMgr
void FUN_0232f06c(void);                                    // NNSi_SndCaptureInit
void FUN_0232ea30(void);                                    // NNSi_SndPlayerInit
void *FUN_02337a28(int flags);                              // SND_RecvCommandReply
int FUN_02337b54(int flags);                                // SND_FlushCommand
void FUN_0232eaa8(void);                                    // NNSi_SndPlayerMain
void FUN_0232f080(void);                                    // NNSi_SndCaptureMain
void FUN_0232ff20(void);                                    // NNSi_SndArcStrmMain

#define SND_COMMAND_NOBLOCK 0

#ifdef __cplusplus
}
#endif

#endif // NNS_SND_H
