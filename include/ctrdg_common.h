#ifndef CTRDG_COMMON_H
#define CTRDG_COMMON_H

// Game Pak (slot-2 cartridge) state shared by the CTRDG functions.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef TRUE
typedef int BOOL;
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
