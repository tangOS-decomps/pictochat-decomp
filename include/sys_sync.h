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

// Copy of the NVRAM user settings the system leaves at 0x02fffc80.
typedef struct UserInfoFlags {
    u16 language : 3;
    u16 gbaScreen : 1;
    u16 backlightLevel : 2;
    u16 autoBoot : 1;
    u16 unk_7 : 2;
    u16 settingsLost : 1;
    u16 birthdaySet : 1;    // bits 10, 13 and 15 gate the range checks
    u16 unk_11 : 2;         // on the fields they are named after
    u16 languageSet : 1;
    u16 unk_14 : 1;
    u16 nicknameSet : 1;
} UserInfoFlags;

typedef struct UserInfo {
    u8 version;             // 0x00
    u8 unk_01;
    u8 favoriteColor;       // 0x02
    u8 birthMonth;          // 0x03
    u8 birthDay;            // 0x04
    u8 unk_05;
    u16 nickname[10];       // 0x06
    u8 nicknameLength;      // 0x1a
    u8 unk_1b;
    u16 comment[26];        // 0x1c
    u8 commentLength;       // 0x50
    u8 unk_51;
    u8 alarmHour;           // 0x52
    u8 alarmMinute;         // 0x53
    u8 unk_54[0x10];
    UserInfoFlags flags;    // 0x64
    u8 unk_66[0xa];
} UserInfo;

// One of the two copies kept in NVRAM.
typedef struct NvramUserInfo {
    UserInfo info;
    u16 saveCount;          // 0x70: 0..0x7f, the newer copy is one ahead
    u16 crc;                // 0x72: CRC16 of info
    u8 unk_74[0xc];
} NvramUserInfo;

#define USER_INFO ((UserInfo *)0x02fffc80)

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

void msl_stub_023371d8(u8 mode);   // selects the shared WRAM bank mapping
void SVC_FastCopy(const void *src, void *dst, u32 control);
void SVC_CpuSet(const void *src, void *dst, u32 control);
void SVC_WaitByLoop(s32 count);

typedef struct SysSyncCallbacks {
    void (*onHandOff)(void);
} SysSyncCallbacks;

extern SysSyncCallbacks *G_02369d08;
#define sysSyncCallbacks G_02369d08

void FUN_0232d36c(void);
void SysSync_SendCommand(u32 command);
int Card_IsCheckBusy(void);
u16 Card_PollRemoved(void);
void Card_WaitCheckIdle(void);
void FUN_02336310(int arg);
void FUN_0233746c(u32 value, void *dst, u32 size);  // 32-byte block fill
void DC_StoreAll(void);
void DC_InvalidateRange(void *start, u32 size);

int FUN_02330938(int lockID, OSLockWord *lock, void (*ctrlFunc)(void));    // lock by word
int FUN_02330998(int lockID, OSLockWord *lock, void (*ctrlFunc)(void));    // unlock by word

#ifdef __cplusplus
}
#endif

#endif // SYS_SYNC_H
