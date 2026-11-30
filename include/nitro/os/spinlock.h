#ifndef NITRO_OS_SPINLOCK_H
#define NITRO_OS_SPINLOCK_H

// NitroSDK os_spinLock: lock words shared between the CPUs, and the card
// and cartridge bus locks built on them.

#include "include/nds/types.h"
#include "include/os_spinlock.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 OS_GetLockID(void);
void OS_InitLock(void);
s32 OS_LockCartridge(u16 lockID);
u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp);
s32 OS_TryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));
s32 OS_TryLockCartridge(u16 lockID);
s32 OS_UnLockCartridge(u16 lockID);
s32 OS_UnlockCartridge(u16 lockID);
void OSi_AllocateCardBus(void);
void OSi_AllocateCartridgeBus(void);
int OSi_DoTryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq);
void OSi_FreeCardBus(void);
void OSi_FreeCartridgeBus(void);

s32 OSi_DoLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq);
s32 OS_LockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));
s32 OSi_DoUnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq);
s32 OS_UnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));
s32 OS_UnLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));
s32 OSi_DoTryLockForWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq);
s32 OS_UnlockCard(u16 lockID);
s32 OS_TryLockCard(u16 lockID);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_SPINLOCK_H
