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

// Listeners told about card events (CARDi_NotifyEvent); the head is at 0x023c10c0.
typedef void (*CARDEventFunction)(void *userdata, u32 event, void *arg);

typedef struct CARDEventListener {
    struct CARDEventListener *next;     // 0x00
    void *userdata;                     // 0x04
    CARDEventFunction callback;         // 0x08
} CARDEventListener;

extern CARDEventListener *G_023c10c0;
#define CARDi_EventListeners G_023c10c0

// card_rom.c statics at 0x023c10c4.
typedef int (*CARDiRomReadFunc)(void *userdata, void *buffer, u32 offset, u32 length);

typedef struct CARDiRomStatics {
    CARDiRomReadFunc readFunc;  // 0x00: how card ROM reads are carried out
    u32 unk_04;
    u32 cachePage;              // 0x08: ROM offset of the page held in G_023c1100
} CARDiRomStatics;

#define CARD_ROM_PAGE_SIZE 512

extern CARDiRomStatics G_023c10c4;
extern u32 G_023c1100[CARD_ROM_PAGE_SIZE / sizeof(u32)];   // the one-page ROM cache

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

#ifdef __cplusplus
}
#endif

#endif // CARD_COMMON_H
