//cpp
// decomp: module=unk_autoload_0 addr=0x0232d530 name=Nvram_ReadUserInfo
#pragma thumb on
#include "include/sys_sync.h"

typedef struct NvramState {
    u16 unk_00;
    u16 nextCount;          // 0x02
} NvramState;

extern "C" NvramState G_023be404;
extern "C" u8 G_023be420[0x100];      // both user info copies as read
#define nvramState G_023be404
#define nvramBuf G_023be420
extern "C" void FUN_0232d9dc(u32 tag, u32 data, int err);  // NVRAM PXI receive callback
extern "C" void FUN_023382ac(int tag, void (*callback)(u32, u32, int));
extern "C" int FUN_0232d6f8(int cmd, u32 offset, u32 size, void *dst);

extern "C" int Nvram_ReadUserInfo(UserInfo *dst)
{
    int invalid = 0;
    NvramUserInfo *copies = (NvramUserInfo *)nvramBuf;

    FUN_023382ac(4, FUN_0232d9dc);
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
