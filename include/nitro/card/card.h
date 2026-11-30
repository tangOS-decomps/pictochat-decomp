#ifndef NITRO_CARD_CARD_H
#define NITRO_CARD_CARD_H

// NitroSDK card: access to the Game Card ROM over the card bus (both CPUs).

#include "include/nds/types.h"
#include "include/pxi_fifo.h"
#include "include/card_common.h"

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

void CARD_Enable(u32 enable);
void CARDi_EndTask(CARDiCommon *cmn);
BOOL CARDi_ExecuteOldTypeTask(CARDiTaskFunc task, BOOL async);
void CARDi_PulledOutCallback(PXIFifoTag tag, u32 data, BOOL err);
void CARDi_NotifyEvent(u32 event, void *arg);
void CARD_TerminateForPulledOut(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_CARD_CARD_H
