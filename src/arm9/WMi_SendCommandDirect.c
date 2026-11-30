// decomp: module=unk_autoload_0 addr=0x0232c484 name=WMi_SendCommandDirect
#include "include/wm_system.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/message.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

int WMi_SendCommandDirect(const void *data, u32 length)
{
    u16 *buffer;
    int result;

    buffer = WmGetCommandBuffer4Arm7();
    if (buffer == NULL) {
        return WM_ERRCODE_FIFO_ERROR;
    }
    MI_CpuCopy8(data, buffer, length);
    DC_StoreRange(buffer, length);
    result = PXI_SendWordByFifo(PXI_FIFO_TAG_WM, (u32)buffer, FALSE);
    OS_SendMessage(&G_023bd8b8, buffer, OS_MESSAGE_BLOCK);
    if (result < 0) {
        return WM_ERRCODE_FIFO_ERROR;
    }
    return WM_ERRCODE_OPERATING;
}

