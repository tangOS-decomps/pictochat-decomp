#ifndef NITRO_CTRDG_CTRDG_H
#define NITRO_CTRDG_CTRDG_H

// NitroSDK ctrdg: detecting and accessing a Game Boy Advance cartridge in
// slot 2.

#include "include/nds/types.h"
#include "include/ctrdg_common.h"
#include "include/pxi_fifo.h"

#ifdef __cplusplus
extern "C" {
#endif

void CTRDG_Init(void);
int CTRDG_IsExisting(void);
void CTRDGi_InitModuleInfo(void);
void CTRDGi_InitTaskInfo(CTRDGTaskInfo *pt);
void CTRDGi_InitTaskThread(CTRDGiTaskWork *work);
void CTRDGi_SendtoPxi(u32 data);
void CTRDGi_TaskThread(void *arg);

int CTRDGi_IsInsertedAtBoot(void);
void CTRDGi_LockByProcessor(u16 lockID, CTRDGLockByProc *info);
void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info);
void CTRDGi_ChangeLatestAccessCycle(CTRDGRomCycle *saved);
void CTRDGi_RestoreAccessCycle(volatile CTRDGRomCycle *saved);
void CTRDGi_InitCommon(void);
void CTRDG_Enable(BOOL enable);
void CTRDG_TerminateForPulledOut(void);
void CTRDGi_CallbackForInitModuleInfo(PXIFifoTag tag, u32 data, BOOL err);
void CTRDGi_PulledOutCallback(PXIFifoTag tag, u32 data, BOOL err);
void CTRDGi_CallbackForSetPhi(PXIFifoTag tag, u32 data, BOOL err);

#ifdef __cplusplus
}
#endif

#endif // NITRO_CTRDG_CTRDG_H
