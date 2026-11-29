//cpp
// decomp: module=unk_autoload_0 addr=0x0232c3cc name=WmGetCommandBuffer4Arm7
#include "include/game_common.h"

#pragma thumb on

namespace CP15 {
void InvalidateDataCache(u32 addr, u32 size);
}

extern "C" {

#define OS_MESSAGE_NOBLOCK 0
#define OS_MESSAGE_BLOCK   1
#define WM_BUF_BUSY        0x8000

extern u8 G_023bd8b8[];         /* OSMessageQueue of free ARM7 command buffers */

BOOL FUN_023312a0(void *queue, void **message, int flags);
BOOL FUN_02331308(void *queue, void *message, int flags);

u16 *WmGetCommandBuffer4Arm7(void)
{
    u16 *buffer;

    if (!FUN_023312a0(G_023bd8b8, (void **)&buffer, OS_MESSAGE_NOBLOCK)) {
        return NULL;
    }
    CP15::InvalidateDataCache((u32)buffer, 2);
    if ((*buffer & WM_BUF_BUSY) == 0) {
        FUN_02331308(G_023bd8b8, buffer, OS_MESSAGE_BLOCK);
        return NULL;
    }
    return buffer;
}

}
