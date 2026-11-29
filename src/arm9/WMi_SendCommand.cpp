//cpp
// decomp: module=unk_autoload_0 addr=0x0232c408 name=WMi_SendCommand
#include "include/game_common.h"

#pragma thumb on

namespace CP15 {
void FlushDataCache(u32 addr, u32 size);
}

extern "C" {

#define WM_ERRCODE_OPERATING  2
#define WM_ERRCODE_FIFO_ERROR 8
#define WM_APIFIFO_BUF_SIZE   0x100
#define PXI_FIFO_TAG_WM       10
#define OS_MESSAGE_BLOCK      1

/* mwcc's stdarg for ARM: arguments live in 4-byte stack slots after the last named one. */
typedef char *va_list;
#define va_start(ap, last) ((ap) = (char *)(((u32)&(last) & ~3) + 4))
#define va_arg(ap, type) (*(type *)(((ap) += 4) - 4))
#define va_end(ap) ((void)0)

extern u8 G_023bd8b8[];

u16 *WmGetCommandBuffer4Arm7(void);
int PXI_SendWordByFifo(int tag, u32 data, BOOL err);
BOOL OS_SendMessage(void *queue, void *message, int flags);

int WMi_SendCommand(u16 command, u16 paramNum, ...)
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
    CP15::FlushDataCache((u32)buffer, WM_APIFIFO_BUF_SIZE);
    result = PXI_SendWordByFifo(PXI_FIFO_TAG_WM, (u32)buffer, FALSE);
    OS_SendMessage(G_023bd8b8, buffer, OS_MESSAGE_BLOCK);
    if (result < 0) {
        return WM_ERRCODE_FIFO_ERROR;
    }
    return WM_ERRCODE_OPERATING;
}

}
