#ifndef OS_SPINLOCK_H
#define OS_SPINLOCK_H

// NitroSDK os_spinLock.c: lock words in main RAM shared between the ARM9 and
// the ARM7, and the card / cartridge bus locks built on them.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NULL
#define NULL 0
#endif

typedef struct OSLockWord {
    vu32 lockFlag;      // ID of the owner while locked, 0 while free
    vu16 ownerID;
    vu16 extension;
} OSLockWord;

#define OS_UNLOCK_ID 0
#define OS_LOCK_SUCCESS 0
#define OS_UNLOCK_SUCCESS 0
#define OS_UNLOCK_ERROR (-2)

#define OS_MAINP_LOCK_ID 0x7f

// Shared lock area at the top of main RAM.
#define HW_LOCK_ID_FLAG_MAIN 0x02ffffb0
#define HW_SHARED_LOCK_BUF 0x02ffffc0
#define HW_CARD_LOCK_BUF 0x02ffffe0
#define HW_CTRDG_LOCK_BUF 0x02ffffe8
#define HW_INIT_LOCK_BUF 0x02fffff0

#define reg_MI_EXMEMCNT (*(vu16 *)0x04000204)
#define REG_MI_EXMEMCNT_CP_MASK 0x0800     // card bus belongs to the ARM7
#define REG_MI_EXMEMCNT_MP_MASK 0x0080     // cartridge bus belongs to the ARM7

void OS_InitLock(void);
s32 OSi_DoLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq);
s32 OS_LockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));
s32 OSi_DoUnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq);
s32 OS_UnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));
s32 OS_UnLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));
s32 OSi_DoTryLockForWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq);

s32 OS_UnlockCard(u16 lockID);
s32 OS_TryLockCard(u16 lockID);
u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp);
s32 OS_UnlockCartridge(u16 lockID);
s32 OS_TryLockCartridge(u16 lockID);
s32 OS_GetLockID(void);

// Functions in this module with no symbols.txt row yet.
s32 OS_TryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));  // OS_TryLockByWord
void OSi_AllocateCardBus(void);    // OSi_AllocateCardBus
void OSi_FreeCardBus(void);    // OSi_FreeCardBus
void OSi_AllocateCartridgeBus(void);    // OSi_AllocateCartridgeBus
void OSi_FreeCartridgeBus(void);    // OSi_FreeCartridgeBus

// ARM routines further up the module, still placeholder names.
u32 MI_SwapWord(u32 value, vu32 *addr);                // MI_SwapWord
void MIi_CpuClear32(u32 value, void *dst, u32 size);      // MIi_CpuClear32
void SVC_WaitByLoop(s32 count);

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);
u32 OS_DisableInterrupts_IrqAndFiq(void);
u32 OS_RestoreInterrupts_IrqAndFiq(u32 state);

#ifdef __cplusplus
}
#endif

#endif // OS_SPINLOCK_H
