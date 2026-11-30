// decomp: module=unk_autoload_0 addr=0x0232d530 name=Nvram_ReadUserInfo
#pragma thumb on
#include "include/sys_sync.h"
#include "include/nvram.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/systemCall.h"
#include "include/nitro/pxi/fifo.h"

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
