// flags: -O4,p
#include "include/ctrdg_pxi.h"
#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/pxi/fifo.h"
#include "include/os_irq.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/systemCall.h"
#include "include/nitro/os/system.h"
#include "include/ctrdg_common.h"

extern CTRDGiTaskWork G_023c1400;

// One-time setup of the Game Pak library.
void CTRDG_Init(void)
{
    if (CTRDGi_Statics.initialized)
        return;
    CTRDGi_Statics.initialized = TRUE;

    CTRDGi_InitCommon();
    CTRDGi_Statics.isPulledOut = FALSE;

    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_CTRDG, PXI_PROC_ARM7))
        ;

    // Ask the ARM7 what is in slot 2, then listen for pull-out reports.
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CTRDG, CTRDGi_CallbackForInitModuleInfo);
    CTRDGi_InitModuleInfo();
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CTRDG, NULL);
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CTRDG, CTRDGi_PulledOutCallback);
    CTRDGi_Statics.callback = NULL;

    CTRDGi_InitTaskThread(&G_023c1400);
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CTRDG_PHI, CTRDGi_CallbackForSetPhi);
    CTRDG_Enable(FALSE);
}

#pragma push
#define reg_POSTFLG (*(vu16 *)0x04000300)       // bit 0: the system has booted
#define reg_MI_EXMEMCNT (*(vu16 *)0x04000204)
#define REG_MI_EXMEMCNT_IFM_MASK 0x8000
#define REG_MI_EXMEMCNT_IFM_SHIFT 15

// Bytes the launcher leaves about slot 2.
#define CTRDG_INFO_IS_EXISTING (*(vu8 *)0x02ffff9b)
#define CTRDG_INFO_VALID (*(vu8 *)0x02ffff9a)

// Buffer the ARM7 fills in; its first 0xc0 bytes double as a header copy.
extern u8 G_023c1340[0xc0];
#define CTRDG_HEADER_COPY ((CTRDGHeader *)G_023c1340)

// The ARM9 CTRDG library was built with these optimizer settings.
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_propagation off

void CTRDGi_InitModuleInfo(void)
{
    CTRDGLockByProc lock;
    CTRDGRomCycle cycle;
    OSIrqMask irqMask;
    u16 ime;
    int ifm;
    int i;

    if (CTRDGi_Statics.unk_00)
        return;
    CTRDGi_Statics.unk_00 = TRUE;
    if (!(reg_POSTFLG & 1))
        return;

    irqMask = OS_SetIrqMask(OS_IE_FIFO_RECV);
    ime = reg_OS_IME;
    reg_OS_IME = 1;

    // Read the header bytes 0x80-0xbf over the slowest bus timing.
    CTRDGi_LockByProcessor(G_023c1310.lockID, &lock);
    ifm = (reg_MI_EXMEMCNT & REG_MI_EXMEMCNT_IFM_MASK) >> REG_MI_EXMEMCNT_IFM_SHIFT;
    CTRDGi_ChangeLatestAccessCycle(&cycle);
    reg_MI_EXMEMCNT = (u16)(reg_MI_EXMEMCNT & ~REG_MI_EXMEMCNT_IFM_MASK);
    DC_InvalidateRange((void *)((u32)G_023c1340 + 0x80), 0x40);
    MIi_DmaCopy16(1, (void *)0x08000080, (void *)((u32)G_023c1340 + 0x80), 0x40, 1);
    reg_MI_EXMEMCNT = (u16)((reg_MI_EXMEMCNT & ~REG_MI_EXMEMCNT_IFM_MASK) | (ifm << REG_MI_EXMEMCNT_IFM_SHIFT));
    CTRDGi_RestoreAccessCycle(&cycle);
    CTRDGi_UnlockByProcessor(G_023c1310.lockID, &lock);

    if (CTRDG_INFO_IS_EXISTING || !CTRDG_INFO_VALID) {
        CTRDGHeader *header = CTRDG_HEADER_COPY;
        CTRDGModuleInfo *info = CTRDG_MODULE_INFO;

        info->moduleID = header->moduleID;
        for (i = 0; i < 3; i++)
            info->exLsiID[i] = header->exLsiID[i];
        info->makerCode = header->makerCode;
        info->gameCode = header->gameCode;
        CTRDG_INFO_IS_EXISTING = CTRDG_IsExisting() ? TRUE : FALSE;
        CTRDG_INFO_VALID = TRUE;
    }

    // Hand the ARM7 a buffer and wait for it to fill it in.
    MIi_CpuCopy32((void *)0xffff0020, G_023c1340 + 4, 0x9c);
    DC_FlushAll();
    CTRDGi_SendtoPxi(CTRDG_PXI_COMMAND_INIT_MODULE_INFO | ((((u32)G_023c1340 - 0x02000000) >> 5) << 6));
    while (CTRDGi_ModuleInfoReady != 1)
        SVC_WaitByLoop(1);

    OS_RestoreIrq(ime);
    OS_SetIrqMask(irqMask);
}
#pragma pop

// PXI handler while CTRDG_Init waits for the module info.
void CTRDGi_CallbackForInitModuleInfo(PXIFifoTag tag, u32 data, BOOL err)
{
    if ((data & CTRDG_PXI_COMMAND_MASK) == CTRDG_PXI_COMMAND_INIT_MODULE_INFO)
        CTRDGi_ModuleInfoReady = TRUE;
    else
        OSi_TerminateAfterExitHook();
}

// PXI handler for Game Pak pull-out reports.
void CTRDGi_PulledOutCallback(PXIFifoTag tag, u32 data, BOOL err)
{
    if ((data & CTRDG_PXI_COMMAND_MASK) == CTRDG_PXI_COMMAND_PULLED_OUT) {
        if (!CTRDGi_Statics.isPulledOut) {
            BOOL terminate = FALSE;

            if (CTRDGi_Statics.callback != NULL)
                terminate = CTRDGi_Statics.callback();
            if (terminate)
                CTRDG_TerminateForPulledOut();
            CTRDGi_Statics.isPulledOut = TRUE;
        }
    } else {
        OSi_TerminateAfterExitHook();
    }
}

#define CTRDG_PXI_COMMAND_TERMINATE 2

// Game Pak pulled out: tell the ARM7 to stop, then stop here too.
void CTRDG_TerminateForPulledOut(void)
{
    CTRDGi_SendtoPxi(CTRDG_PXI_COMMAND_TERMINATE);
    OSi_TerminateAfterExitHook();
}

// PXI handler: the ARM7 has set the PHI clock output.
void CTRDGi_CallbackForSetPhi(PXIFifoTag tag, u32 data, BOOL err)
{
    CTRDGi_Statics.phiWait = FALSE;
}
