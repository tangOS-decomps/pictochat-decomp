// flags: -O4,p
#include "include/sys_sync.h"
#include "include/nitro/mi/wram.h"
#include "include/nitro/os/systemCall.h"
#include "include/nitro/gx/gx.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/spinlock.h"
#include "include/nitro/spi/tp.h"
#include "include/nitro/rtc/rtc.h"
#include "include/nitro/pxi/fifo.h"

#pragma push
#pragma thumb on

#define REG_EXMEMCNT (*(vu16 *)0x04000204)

void SysSync_Init(SysSyncCallbacks *callbacks)
{
    u32 zero;

    sysSyncLocal.unk_14 = (void *)0x027ff800;
    sysSyncLocal.shared = SYSSYNC_SHARED;
    sysSyncLocal.userInfo = (void *)0x02fffc80;
    REG_EXMEMCNT |= 0x8000;
    MI_SetWramBank(3);
    zero = 0;  // fill source for the clear below
    SVC_CpuSetFast(&zero, SYSSYNC_SHARED, 0x01000000 | sizeof(SysSyncShared) / 4);
    sysSyncCallbacks = callbacks;
    SYSSYNC_SHARED->state = 2;
}
#pragma pop

#pragma push
#pragma thumb on

// Steps the start-up handshake. Returns 0 while it is still running, 2 once
// the ARM7 has signalled completion, or 3 when the hand-off callback ran.
int SysSync_Update(void)
{
    SysSyncShared *shared = SYSSYNC_SHARED;
    int result;

    SysSync_ReadShared();
    switch (shared->state) {
    case 2:
        SysSync_ApplyTouchCalibration();
        FUN_0232d36c();
        SysSync_SetFlags(0x20000000);
        shared->state = 3;
        break;
    case 3:
        shared->state = 8;
        break;
    case 6:
        if (shared->flags & 0x1000) {
            SysSync_SetFlags(0x400);
            MIi_CpuClearFast(0, (void *)0x02000000, 0x300000);
            DC_StoreAll();
            SysSync_SendCommand(8);
            shared->state = 8;
        }
        break;
    case 8: {
        vu32 *flags = &SYSSYNC_SHARED->flags;
        if (*flags & 0x08000000) {
            result = 2;
            if (*flags & 0x80) {
                sysSyncCallbacks->onHandOff();
                result = 3;
            } else {
                GX_VBlankIntr(0);
            }
            SysSync_SendCommand(9);
            SYSSYNC_SHARED->state = 3;
            Card_WaitCheckIdle();
            SysSync_ClearFlags(0xc80017c0);
            return result;
        }
        break;
    }
    }
    return 0;
}
#pragma pop

#pragma push
#pragma thumb on

// Raises the flag that state 8 of SysSync_Update waits for, unless flag 8 is
// already up.
void SysSync_RequestFinish(void)
{
    if (!(SYSSYNC_SHARED->flags & 8))
        SysSync_SetFlags(0x08000000);
}
#pragma pop

#pragma push
#pragma thumb on

// Bit 0x80 makes SysSync_Update run the onHandOff callback when it finishes.
void SysSync_RequestHandOff(void)
{
    SysSync_SetFlags(0x80000080);
}
#pragma pop

#pragma push
#pragma thumb on

void SysSync_SetFlags(u32 mask)
{
    SysSyncFlags *sync = SYSSYNC_FLAGS;
    u16 ime = REG_IME;
    REG_IME = 0;
    OS_LockByWord(SYSSYNC_LOCK_ID, &sync->lock, NULL);
    sync->flags |= mask;
    OS_UnLockByWord(SYSSYNC_LOCK_ID, &sync->lock, NULL);
    (void)REG_IME;
    REG_IME = ime;
}
#pragma pop

#pragma push
#pragma thumb on

void SysSync_ClearFlags(u32 mask)
{
    SysSyncFlags *sync = SYSSYNC_FLAGS;
    u16 ime = REG_IME;
    REG_IME = 0;
    OS_LockByWord(SYSSYNC_LOCK_ID, &sync->lock, NULL);
    sync->flags &= ~mask;
    OS_UnLockByWord(SYSSYNC_LOCK_ID, &sync->lock, NULL);
    (void)REG_IME;
    REG_IME = ime;
}
#pragma pop

#pragma push
#pragma thumb on

void SysSync_LoadUserInfo(void)
{
    u32 zero;
    int invalid = Nvram_ReadUserInfo(USER_INFO);

    SYSSYNC_SHARED->userInfoInvalid = invalid;
    if (invalid) {
        zero = 0;
        SVC_CpuSetFast(&zero, USER_INFO, 0x01000000 | sizeof(UserInfo) / 4);
        USER_INFO->version = 5;
        USER_INFO->flags.backlightLevel = 2;
        USER_INFO->flags.language = 1;
        USER_INFO->flags.settingsLost = 1;
        USER_INFO->birthMonth = 1;
        USER_INFO->birthDay = 1;
    }
}
#pragma pop

#pragma push
#pragma thumb on

// Touch-screen calibration points in the NVRAM user info copy.
#define USER_INFO_TP_RAW_X1 (*(u16 *)0x02fffcd8)
#define USER_INFO_TP_RAW_Y1 (*(u16 *)0x02fffcda)
#define USER_INFO_TP_DX1 (*(u8 *)0x02fffcdc)
#define USER_INFO_TP_DY1 (*(u8 *)0x02fffcdd)
#define USER_INFO_TP_RAW_X2 (*(u16 *)0x02fffcde)
#define USER_INFO_TP_RAW_Y2 (*(u16 *)0x02fffce0)
#define USER_INFO_TP_DX2 (*(u8 *)0x02fffce2)
#define USER_INFO_TP_DY2 (*(u8 *)0x02fffce3)

void SysSync_ApplyTouchCalibration(void)
{
    TPCalibrateParam param;

    TP_CalcCalibrateParam(&param, USER_INFO_TP_RAW_X1, USER_INFO_TP_RAW_Y1, USER_INFO_TP_DX1, USER_INFO_TP_DY1,
                 USER_INFO_TP_RAW_X2, USER_INFO_TP_RAW_Y2, USER_INFO_TP_DX2, USER_INFO_TP_DY2);
    TP_SetCalibrateParam(&param);
}
#pragma pop

#pragma push
#pragma thumb on

void FUN_0232d36c(void)
{
    RTCRawAdjust param;

    param.adjust = *(u8 *)0x02fffce7;
    RTCi_SetRegAdjust(&param);
}
#pragma pop

#pragma push
#pragma thumb on

void SysSync_SendCommand(u32 command)
{
    PXI_SendWordByFifo(2, command, 0);
}
#pragma pop

#pragma push
#pragma thumb on

void SysSync_ReadShared(void)
{
    // The ARM7 may be writing these; each is read twice and the second read kept.
    (void)SYSSYNC_SHARED->state;
    sysSyncLocal.state = SYSSYNC_SHARED->state;
    (void)SYSSYNC_SHARED->unk_24;
    sysSyncLocal.unk_0c = SYSSYNC_SHARED->unk_24;
    if (SYSSYNC_SHARED->flags != sysSyncLocal.flags) {
        (void)SYSSYNC_SHARED->flags;
        sysSyncLocal.flags = SYSSYNC_SHARED->flags;
    }
}
#pragma pop

void FUN_0232d3c4(void)
{
}

#pragma push
#pragma thumb on

void SysSync_WaitAndLoadUserInfo(void)
{
    if (!(SYSSYNC_SHARED->flags & 0x4000)) {
        do {
            SVC_WaitByLoop(0x1000);
        } while (!(SYSSYNC_SHARED->flags & 0x4000));
    }
    SysSync_LoadUserInfo();
    SysSync_SetFlags(0x8000);
}
#pragma pop

#pragma push
#pragma thumb on

u16 Card_PollRemoved(void)
{
    if (!SysSync_IsCardCheckEnabled())
        return 0;
    switch (cardCheck.state) {
    case 0:
        if (OS_TryLockCard(cardCheck.lockID) == 0) {
            Card_SendChipIdCommand();
            cardCheck.state = 1;
        }
        break;
    case 1:
        if (REG_CARD_CTRL & 0x00800000) {
            if (REG_CARD_DATA != BOOT_CARD_ID) {
                if ((SYSSYNC_SHARED->flags & 2) ? 1 : 0)
                    cardCheck.removed = 1;
            }
            OS_UnlockCard(cardCheck.lockID);
            cardCheck.state = 0;
        }
        break;
    }
    return cardCheck.removed;
}
#pragma pop

#pragma push
#pragma thumb on

void Card_WaitCheckIdle(void)
{
    while (Card_IsCheckBusy())
        Card_PollRemoved();
}
#pragma pop

#pragma push
#pragma thumb on

int Card_IsCheckBusy(void)
{
    return cardCheck.state == 1;
}
#pragma pop

#pragma push
#pragma thumb on

int SysSync_IsCardCheckEnabled(void)
{
    return (SYSSYNC_SHARED->flags & 0x200) != 0;
}
#pragma pop

#pragma push
#pragma thumb on

void Card_SendChipIdCommand(void)
{
    u32 command[2];

    command[0] = 0;
    command[1] = 0xb8000000;    // read chip ID
    Card_SetCommand(command);
    REG_CARD_CTRL = cardCheck.romCtrl | 0xa7000000;
}
#pragma pop

#pragma push
#pragma thumb on

#define REG_CARD_MASTER_CNT (*(vu8 *)0x040001a1)
#define REG_CARD_CMD ((vu8 *)0x040001a8)

// Loads an 8-byte game card command into the command registers, most
// significant byte first. command[1] holds the first four bytes.
void Card_SetCommand(const u32 *command)
{
    int i;
    vu8 *cmd;

    REG_CARD_MASTER_CNT = 0x80;
    for (i = 0, cmd = REG_CARD_CMD; i < 2; i++, cmd += 4) {
        u32 word = command[1 - i];
        cmd[0] = (u8)(word >> 24);
        cmd[1] = (u8)(word >> 16);
        cmd[2] = (u8)(word >> 8);
        cmd[3] = (u8)word;
    }
}
#pragma pop
