#ifndef CTRDG_COMMON_H
#define CTRDG_COMMON_H

// Game Pak (slot-2 cartridge) state shared by the CTRDG functions.

#include "include/nds/types.h"
#include "include/os_thread.h"

#ifdef __cplusplus
extern "C" {
#endif

// What the launcher found in slot 2 at boot (HW_CTRDG_MODULE_INFO_BUF).
typedef struct CTRDGModuleInfo {
    u16 moduleID;           // 0xffff when nothing was inserted
    u8 exLsiID[3];
    u8 isAgbCartridge : 1;  // 0x05
    u8 detectPullOut : 1;
    u8 rsv : 6;
    u16 makerCode;          // 0x06
    u32 gameCode;           // 0x08
} CTRDGModuleInfo;

#define CTRDG_MODULE_INFO ((CTRDGModuleInfo *)0x02fffc30)

// Slot-2 bus timing fields of EXMEMCNT, saved while the slowest timing is in use.
typedef struct CTRDGRomCycle {
    int c1;                 // bits 2-3
    int c2;                 // bit 4
} CTRDGRomCycle;

typedef struct CTRDGLockByProc {
    u32 locked;             // the ARM9 already held the slot-2 lock
    u32 irq;                // interrupt state to restore on unlock
} CTRDGLockByProc;

typedef struct CTRDGWork {
    u32 accessEnabled;      // 0x00 set by CTRDG_Enable
    u16 unk_04;
    u16 lockID;             // 0x06
} CTRDGWork;

extern CTRDGWork G_023c130c;

struct CTRDGTaskInfo;
typedef u32 (*CTRDGTaskFunc)(struct CTRDGTaskInfo *info);

// One request for the Game Pak task thread.
typedef struct CTRDGTaskInfo {
    CTRDGTaskFunc task;         // 0x00 runs on the task thread
    CTRDGTaskFunc callback;     // 0x04 runs after it, interrupts off
    u32 result;                 // 0x08
    u8 *data;                   // 0x0c
    u8 *adr;                    // 0x10
    u32 offset;                 // 0x14
    u32 size;                   // 0x18
    u8 *dst;                    // 0x1c
    u16 sec_num;                // 0x20
    u8 busy;                    // 0x22
    u8 param[1];                // 0x23
} CTRDGTaskInfo;

// Game Pak header, as read over the slot 2 bus or copied by the ARM7.
typedef struct CTRDGHeader {
    u8 unk_00[0xac];
    u32 gameCode;           // 0xac
    u16 makerCode;          // 0xb0
    u8 isRomCode;           // 0xb2: CTRDG_IS_ROM_CODE on a DS option cartridge
    u8 unk_b3[2];
    u8 exLsiID[3];          // 0xb5
    u8 unk_b8[6];
    u16 moduleID;           // 0xbe
} CTRDGHeader;

#define CTRDG_IS_ROM_CODE 0x96
#define CTRDG_HEADER ((CTRDGHeader *)0x08000000)
#define CTRDG_AGB_MODULE_ID (*(u16 *)0x0801fffe)   // last halfword of the first 128 KB

typedef struct CTRDGiTaskWork {
    OSThread thread;            // 0x00
    CTRDGTaskInfo *volatile task;   // 0xc0 queued task, or NULL
    CTRDGTaskInfo endTask;      // 0xc4
} CTRDGiTaskWork;

extern CTRDGiTaskWork *G_023c14e8;     // task work area once the thread is running
extern CTRDGTaskInfo G_023c14ec;       // request slot shared by the CTRDG task API

// G_023c14ec.busy as CTRDGi_TaskThread reaches it: the ROM holds a pool word of
// 0x023c1508 (G_023c14ec + 0x1c) and stores at +6. Spelling it G_023c14ec.busy
// gives a different pool word, so the thread keeps this view.
typedef struct CTRDGiTaskBusyView {
    u8 unk_00[6];
    u8 busy;                    // 0x06 = G_023c14ec.busy
} CTRDGiTaskBusyView;

extern CTRDGiTaskBusyView G_023c1508;

#define CTRDG_TASK_STACK_SIZE 0x400
extern u64 G_023c1510[CTRDG_TASK_STACK_SIZE / sizeof(u64)];   // the task thread's stack

#ifdef __cplusplus
}
#endif

#endif // CTRDG_COMMON_H
