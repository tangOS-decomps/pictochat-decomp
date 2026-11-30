// decomp: module=unk_autoload_0 addr=0x0232c408 name=WMi_SendCommand
#include "include/wm_system.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/message.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

int WMi_SendCommand(int command, u16 paramNum, ...)
{
    va_list args;
    s32 i;
    int result;
    u16 *buffer;

    buffer = WmGetCommandBuffer4Arm7();
    if (buffer == NULL) {
        return WM_ERRCODE_FIFO_ERROR;
    }
    buffer[0] = command;
    va_start(args, paramNum);
    for (i = 0; i < paramNum; i++) {
        ((u32 *)buffer)[i + 1] = va_arg(args, u32);
    }
    va_end(args);
    DC_StoreRange(buffer, WM_APIFIFO_BUF_SIZE);
    result = PXI_SendWordByFifo(PXI_FIFO_TAG_WM, (u32)buffer, FALSE);
    OS_SendMessage(&G_023bd8b8, buffer, OS_MESSAGE_BLOCK);
    if (result < 0) {
        return WM_ERRCODE_FIFO_ERROR;
    }
    return WM_ERRCODE_OPERATING;
}

