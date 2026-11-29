#ifndef NITRO_OS_SPINLOCK_H
#define NITRO_OS_SPINLOCK_H

// NitroSDK os/spinlock: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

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

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_SPINLOCK_H
