//cpp
// decomp: module=unk_autoload_0 addr=0x0232d2cc name=SysSync_LoadUserInfo
#pragma thumb on
#include "include/sys_sync.h"

extern "C" void SVC_CpuSetFast(const void *src, void *dst, u32 control);

extern "C" void SysSync_LoadUserInfo(void)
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
