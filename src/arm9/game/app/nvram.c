// flags: -O4,p
#include "include/sys_sync.h"
#include "include/nvram.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/systemCall.h"
#include "include/nitro/pxi/fifo.h"

#pragma push
#pragma thumb on

extern u8 G_023be420[0x100];      // both user info copies as read
#define nvramBuf G_023be420
int FUN_0232d6f8(int cmd, u32 offset, u32 size, void *dst);

int Nvram_ReadUserInfo(UserInfo *dst)
{
    int invalid = 0;
    NvramUserInfo *copies = (NvramUserInfo *)nvramBuf;

    PXI_SetFifoRecvCallback(NVRAM_PXI_TAG, (PXIFifoCallback)Nvram_OnPxiReply);
    while (FUN_0232d6f8(1, SYSSYNC_SHARED->nvramUserInfoOffset, sizeof(NvramUserInfo), &copies[0]) == 0)
        ;
    while (FUN_0232d6f8(1, SYSSYNC_SHARED->nvramUserInfoOffset + 0x100, sizeof(NvramUserInfo), &copies[1]) == 0)
        ;
    DC_InvalidateRange(copies, sizeof(NvramUserInfo) * 2);
    if (Nvram_SelectUserInfoCopy(copies)) {
        invalid = 1;
        nvramState.nextCount = 1;
    } else {
        NvramUserInfo *copy = &copies[nvramUserInfoIndex];
        nvramState.nextCount = (u8)((copy->saveCount + 1) & 0x7f);
        if (dst != NULL)
            SVC_CpuSet(copy, dst, sizeof(UserInfo) / 2);
    }
    return invalid;
}
#pragma pop

#pragma push
#pragma thumb on

int Nvram_CheckUserInfoFields(const UserInfo *info)
{
    if (info->flags.languageSet && info->flags.language >= 6)
        return 0;
    if (info->flags.birthdaySet && (info->birthMonth > 12 || info->birthDay > 31))
        return 0;
    if (info->flags.nicknameSet && info->nicknameLength > 10)
        return 0;
    if (info->commentLength > 26)
        return 0;
    if (info->alarmHour > 23 || info->alarmMinute > 59)
        return 0;
    return 1;
}
#pragma pop

#pragma push
#pragma thumb on

// Checks both NVRAM copies and selects the one to use. Returns 1 when
// neither copy is usable.
int Nvram_SelectUserInfoCopy(NvramUserInfo *copies)
{
    u16 valid = 0;
    u16 i;

    for (i = 0; i < 2; i++) {
        NvramUserInfo *copy = &copies[i];
        u16 crc = SVC_GetCRC16(0xffff, copy, sizeof(UserInfo));
        if (crc == copy->crc && copy->saveCount < 0x80 && copy->info.version == 5 &&
            Nvram_CheckUserInfoFields(&copy->info))
            valid |= 1 << i;
    }
    if (valid == 3) {
        if ((u8)((copies[0].saveCount + 1) & 0x7f) == copies[1].saveCount)
            nvramUserInfoIndex = 1;
        else
            nvramUserInfoIndex = 0;
    } else if (valid != 0) {
        for (nvramUserInfoIndex = 0; nvramUserInfoIndex < 2; nvramUserInfoIndex++) {
            if ((1 << nvramUserInfoIndex) & valid)
                break;
        }
    } else {
        return 1;
    }
    return 0;
}
#pragma pop

#pragma push
#pragma thumb on

// PXI tag 4 callback: records the reply and wakes the command loop. It hands the
// result back in r0 although PXIFifoCallback returns nothing (the bytes reload it),
// so Nvram_ReadUserInfo registers it through a cast.
u16 Nvram_OnPxiReply(int tag, u32 data, BOOL err)
{
    nvramState.result = (u8)data;
    nvramState.done = TRUE;
    if (err)
        nvramState.result = 0xff;
    return nvramState.result;
}
#pragma pop
