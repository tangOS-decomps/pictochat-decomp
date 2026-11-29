#ifndef SYS_SYNC_H
#define SYS_SYNC_H

// Start-up handshake with the ARM7 through a small block of main memory both
// CPUs can see (0x02fff860), plus the ARM9's cached copy of it.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NULL
#define NULL 0
#endif

#define REG_IME (*(vu16 *)0x04000208)

typedef struct OSLockWord {
    vu32 lockFlag;
    vu16 ownerID;
    vu16 extension;
} OSLockWord;

#define SYSSYNC_LOCK_ID 0x6e

typedef struct SysSyncShared {
    u32 unk_00;
    u32 userInfoInvalid;    // 0x04: nonzero when the NVRAM user info failed to load
    u32 nvramUserInfoOffset;    // 0x08
    u8 unk_0c[0x14];
    vu32 state;             // 0x20
    vu32 unk_24;            // 0x24
    OSLockWord lock;        // 0x28: guards flags
    vu32 flags;             // 0x30
} SysSyncShared;

// The lock and the flag word it guards, as one unit.
typedef struct SysSyncFlags {
    OSLockWord lock;
    vu32 flags;
} SysSyncFlags;

#define SYSSYNC_FLAGS ((SysSyncFlags *)0x02fff888)

#define SYSSYNC_SHARED ((SysSyncShared *)0x02fff860)

typedef struct SysSyncLocal {
    SysSyncShared *shared;  // 0x00
    void *userInfo;         // 0x04
    u32 flags;              // 0x08
    u32 unk_0c;             // 0x0c
    u32 state;              // 0x10
    void *unk_14;           // 0x14
} SysSyncLocal;

extern SysSyncLocal sysSyncLocal;

void SysSync_SetFlags(u32 mask);
void SysSync_ClearFlags(u32 mask);
void SysSync_ReadShared(void);
void SysSync_ApplyTouchCalibration(void);
void FUN_0232d2cc(void);

int FUN_02330938(int lockID, OSLockWord *lock, void (*ctrlFunc)(void));    // lock by word
int FUN_02330998(int lockID, OSLockWord *lock, void (*ctrlFunc)(void));    // unlock by word

#ifdef __cplusplus
}
#endif

#endif // SYS_SYNC_H
