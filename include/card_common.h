#ifndef CARD_COMMON_H
#define CARD_COMMON_H

// State of the CARD library on the ARM9: the shared command block it posts
// to the ARM7, the lock bookkeeping, and the worker thread that runs requests.

#include "include/nds/types.h"
#include "include/os_thread.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OS_LOCK_ID_ERROR (-3)

typedef int BOOL;
#define TRUE 1
#define FALSE 0

// CARDiCommon.flag bits
#define CARD_STAT_BUSY 0x0004
#define CARD_STAT_TASK 0x0008   // a task is waiting for the worker thread
#define CARD_STAT_REQ 0x0040

typedef struct CARDiCommandArg {
    u32 result;
} CARDiCommandArg;

struct CARDiCommon;
typedef void (*CARDiTaskFunc)(struct CARDiCommon *cmn);
typedef void (*CARDiCallback)(void *arg);

typedef struct CARDiCommon {
    CARDiCommandArg *cmd;   // 0x00 command block shared with the ARM7 (G_023c0b40)
    u32 flag;               // 0x04 CARD_STAT_* bits; bit 3 = a task is queued
    u32 priority;           // 0x08 worker thread priority
    s32 unk_0c;
    s32 unk_10;
    s32 lockOwner;          // 0x14
    u32 lockRef;            // 0x18
    u32 unk_1c;
    u32 unk_20;
    u32 unk_24;
    OSThread thread;        // 0x28 worker thread
    u8 threadStack[0x400];  // 0xe8
    CARDiTaskFunc task;     // 0x4e8
    CARDiCallback callback; // 0x4ec user callback for the finished request
    void *callbackArg;      // 0x4f0
    OSThreadQueue busyQueue;    // 0x4f4 threads waiting for the card to go idle
} CARDiCommon;

extern CARDiCommon G_023c0ba0;
#define CARDi_COMMON ((CARDiCommon *)&G_023c0ba0)
extern u32 G_023c0b34;      // set by CARD_Enable

void CARD_Enable(u32 enable);
void CARDi_EndTask(CARDiCommon *cmn);
BOOL CARDi_ExecuteOldTypeTask(CARDiTaskFunc task, BOOL async);

#ifdef __cplusplus
}
#endif

#endif // CARD_COMMON_H
