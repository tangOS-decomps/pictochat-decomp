#ifndef SYS_SYNC_H
#define SYS_SYNC_H

// Start-up handshake with the ARM7 through a small block of main memory both
// CPUs can see (0x02fff860), plus the ARM9's cached copy of it.

#include "include/nds/types.h"
#include "include/os_spinlock.h"
#include "include/owner_info.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NULL
#define NULL 0
#endif

#define REG_IME (*(vu16 *)0x04000208)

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
    u8 unk_34[0x38];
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

extern SysSyncLocal G_023be3e0;
#define sysSyncLocal G_023be3e0

// One of the two copies kept in NVRAM.
typedef struct NvramUserInfo {
    UserInfo info;
    u16 saveCount;          // 0x70: 0..0x7f, the newer copy is one ahead
    u16 crc;                // 0x72: CRC16 of info
    u8 unk_74[0xc];
} NvramUserInfo;

extern u16 G_02369d0c;      // which NVRAM copy is current (0 or 1)
#define nvramUserInfoIndex G_02369d0c

int Nvram_CheckUserInfoFields(const UserInfo *info);
int Nvram_SelectUserInfoCopy(NvramUserInfo *copies);

// Card pull-out check: the card's chip ID is re-read and compared with the
// one recorded at boot (0x027ff800).
typedef struct CardCheck {
    u32 state;              // 0: idle, 1: ID command sent
    u32 romCtrl;            // extra REG_CARD_CTRL bits for the command
    u16 lockID;
    u16 removed;
} CardCheck;

extern CardCheck G_023be3f8;
#define cardCheck G_023be3f8

#define REG_CARD_CTRL (*(vu32 *)0x040001a4)
#define REG_CARD_DATA (*(vu32 *)0x04100010)
#define BOOT_CARD_ID (*(u32 *)0x027ff800)

void SysSync_SetFlags(u32 mask);
void SysSync_ClearFlags(u32 mask);
void SysSync_ReadShared(void);
void SysSync_ApplyTouchCalibration(void);
void SysSync_LoadUserInfo(void);
int SysSync_IsCardCheckEnabled(void);
int Nvram_ReadUserInfo(UserInfo *dst);
void Card_SendChipIdCommand(void);
void Card_SetCommand(const u32 *command);

typedef struct SysSyncCallbacks {
    void (*onHandOff)(void);
} SysSyncCallbacks;

extern SysSyncCallbacks *G_02369d08;

void SysSync_Init(SysSyncCallbacks *callbacks);
#define sysSyncCallbacks G_02369d08

void FUN_0232d36c(void);
void SysSync_SendCommand(u32 command);
int Card_IsCheckBusy(void);
u16 Card_PollRemoved(void);
void Card_WaitCheckIdle(void);

#ifdef __cplusplus
}
#endif

#endif // SYS_SYNC_H
