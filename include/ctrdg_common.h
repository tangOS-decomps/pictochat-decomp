#ifndef CTRDG_COMMON_H
#define CTRDG_COMMON_H

// Game Pak (slot-2 cartridge) state shared by the CTRDG functions.

#include "include/nds/types.h"
#include "include/os_thread.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef int BOOL;
#ifndef TRUE
#define TRUE 1
#define FALSE 0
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
    u8 unk_0c[0x18];
} CTRDGTaskInfo;

typedef struct CTRDGiTaskWork {
    OSThread thread;            // 0x00
    CTRDGTaskInfo *volatile task;   // 0xc0 queued task, or NULL
    CTRDGTaskInfo endTask;      // 0xc4
} CTRDGiTaskWork;

extern CTRDGiTaskWork *G_023c14e8;     // task work area once the thread is running

int CTRDGi_IsInsertedAtBoot(void);
int CTRDG_IsExisting(void);
void CTRDGi_LockByProcessor(u16 lockID, CTRDGLockByProc *info);
void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info);
void CTRDGi_ChangeLatestAccessCycle(CTRDGRomCycle *saved);
void CTRDGi_RestoreAccessCycle(volatile CTRDGRomCycle *saved);

#ifdef __cplusplus
}
#endif

#endif // CTRDG_COMMON_H
