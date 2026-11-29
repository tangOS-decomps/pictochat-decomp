#ifndef NITRO_CARD_CARD_H
#define NITRO_CARD_CARD_H

// NitroSDK card/card: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/pxi_fifo.h"

#ifdef __cplusplus
extern "C" {
#endif

void CARD_Init(void);
void CARD_InitPulledOutCallback(void);
void CARDi_InitCommand(void);
void CARDi_InitRomReadFunc(void);
void CARDi_OnFifoRecv(PXIFifoTag tag, u32 data, BOOL err);
int CARDi_ReadRomWithCPU(void *userdata, void *buffer, u32 offset, u32 length);
void CARDi_ResetLockOwner(void);
void CARDi_SendPxiWord(u32 data, s32 retryWait);
void CARDi_SetRomOp(u32 command, u32 offset);
void CARDi_StartReadPage(u32 offset);
void CARDi_TaskThread(void *arg);

#ifdef __cplusplus
}
#endif

#endif // NITRO_CARD_CARD_H
