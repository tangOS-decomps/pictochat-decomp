//cpp
// decomp: module=unk_autoload_0 addr=0x0232d64c name=Nvram_SelectUserInfoCopy
#pragma thumb on
#include "include/sys_sync.h"


extern "C" u16 SVC_GetCRC16(u16 start, const void *data, u32 size);

// Checks both NVRAM copies and selects the one to use. Returns 1 when
// neither copy is usable.
extern "C" int Nvram_SelectUserInfoCopy(NvramUserInfo *copies)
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
