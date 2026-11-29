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
extern "C" u16 G_02369d0c;             // which copy is current
#define nvramState G_023be404
#define nvramBuf G_023be420
#define nvramUserInfoIndex G_02369d0c
extern "C" void FUN_0232d9dc(u32 tag, u32 data, int err);  // NVRAM PXI receive callback
extern "C" void FUN_023382ac(int tag, void (*callback)(u32, u32, int));
extern "C" int FUN_0232d6f8(int cmd, u32 offset, u32 size, void *dst);
extern "C" int FUN_0232d64c(const void *buf);
extern "C" void DC_InvalidateRange(void *start, u32 size);

extern "C" int Nvram_ReadUserInfo(UserInfo *dst)
{
    int invalid = 0;
    u8 *buf = nvramBuf;

    FUN_023382ac(4, FUN_0232d9dc);
    while (FUN_0232d6f8(1, SYSSYNC_SHARED->nvramUserInfoOffset, 0x80, buf) == 0)
        ;
    while (FUN_0232d6f8(1, SYSSYNC_SHARED->nvramUserInfoOffset + 0x100, 0x80, buf + 0x80) == 0)
        ;
    DC_InvalidateRange(buf, 0x100);
    if (FUN_0232d64c(buf)) {
        invalid = 1;
        nvramState.nextCount = 1;
    } else {
        u8 *copy = buf + nvramUserInfoIndex * 0x80;
        nvramState.nextCount = (u8)((*(u16 *)(copy + 0x70) + 1) & 0x7f);
        if (dst != NULL)
            SVC_CpuSet(copy, dst, 0x38);
    }
    return invalid;
}
