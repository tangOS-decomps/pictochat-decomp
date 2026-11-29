#include "include/ctrdg_pxi.h"
#include "include/os_irq.h"

#define reg_POSTFLG (*(vu16 *)0x04000300)       // bit 0: the system has booted
#define reg_MI_EXMEMCNT (*(vu16 *)0x04000204)
#define REG_MI_EXMEMCNT_IFM_MASK 0x8000
#define REG_MI_EXMEMCNT_IFM_SHIFT 15

#define OS_IE_FIFO_RECV (1 << 18)

// Bytes the launcher leaves about slot 2.
#define CTRDG_INFO_IS_EXISTING (*(vu8 *)0x02ffff9b)
#define CTRDG_INFO_VALID (*(vu8 *)0x02ffff9a)

// The part of a Game Pak header the module info is built from.
typedef struct CTRDGRomHeader {
    u8 unk_00[0xac];
    u32 gameCode;           // 0xac
    u16 makerCode;          // 0xb0
    u8 unk_b2[3];
    u8 exLsiID[3];          // 0xb5
    u8 unk_b8[6];
    u16 moduleID;           // 0xbe
} CTRDGRomHeader;

// Buffer the ARM7 fills in; its first 0xc0 bytes double as a header copy.
extern u8 G_023c1340[0xc0];
#define CTRDG_HEADER_COPY ((CTRDGRomHeader *)G_023c1340)

void MIi_DmaCopy16(u32 dmaNo, const void *src, void *dst, u32 size, u32 unk);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);    // MIi_CpuCopy32
void DC_InvalidateRange(void *start, u32 size);
void DC_FlushAll(void);
void CTRDGi_SendtoPxi(u32 data);
void SVC_WaitByLoop(s32 count);

// The ARM9 CTRDG library was built with these optimizer settings.
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_propagation off

// decomp: module=unk_autoload_0 addr=0x02332a44 name=CTRDGi_InitModuleInfo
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
        CTRDGRomHeader *header = CTRDG_HEADER_COPY;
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
