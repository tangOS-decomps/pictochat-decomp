// decomp: module=unk_autoload_0 addr=0x0232c3cc name=WmGetCommandBuffer4Arm7
#include "include/wm_system.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/message.h"

#pragma thumb on

#define WM_BUF_BUSY        0x8000

u16 *WmGetCommandBuffer4Arm7(void)
{
    u16 *buffer;

    if (!OS_ReceiveMessage(&G_023bd8b8, (OSMessage *)&buffer, OS_MESSAGE_NOBLOCK)) {
        return NULL;
    }
    DC_InvalidateRange(buffer, 2);
    if ((*buffer & WM_BUF_BUSY) == 0) {
        OS_JamMessage(&G_023bd8b8, buffer, OS_MESSAGE_BLOCK);
        return NULL;
    }
    return buffer;
}
