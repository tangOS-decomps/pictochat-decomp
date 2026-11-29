#ifndef NITRO_PXI_FIFO_H
#define NITRO_PXI_FIFO_H

// NitroSDK pxi_fifo: tagged messages between the ARM9 and the ARM7 over the
// IPC FIFO.

#include "include/nds/types.h"
#include "include/pxi_fifo.h"

#ifdef __cplusplus
extern "C" {
#endif

void PXI_Init(void);
void PXI_InitFifo(void);
BOOL PXI_IsCallbackReady(PXIFifoTag fifotag, int proc);
int PXI_SendWordByFifo(PXIFifoTag fifotag, u32 data, BOOL err);
void PXI_SetFifoRecvCallback(PXIFifoTag fifotag, PXIFifoCallback callback);
void PXIi_HandlerRecvFifoNotEmpty(void);
#ifdef SDK_ARM7
int PXIi_SetToFifo(u32 data);   // inline on the ARM9 (pxi_fifo.h)
#endif

#ifdef __cplusplus
}
#endif

#endif // NITRO_PXI_FIFO_H
