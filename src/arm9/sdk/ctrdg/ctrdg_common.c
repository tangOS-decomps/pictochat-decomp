// flags: -O4,p
#include "include/ctrdg_common.h"
#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/os/spinlock.h"
#include "include/nitro/os/systemCall.h"
#include "include/ctrdg_pxi.h"
#include "include/nitro/os/interrupt.h"
#include "include/nds/types.h"
#include "include/nitro/pxi/fifo.h"
#include "include/os_protection_region.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/protectionRegion.h"

// TRUE when the launcher found a Game Pak in slot 2 at boot.
int CTRDGi_IsInsertedAtBoot(void)
{
    if (CTRDG_MODULE_INFO->moduleID != 0xffff)
        return 1;
    return 0;
}

#define SVC_CPUSET_FILL32(words) (0x05000000 | (words))

// Clears the CTRDG work area and takes a lock ID for the Game Pak bus.
void CTRDGi_InitCommon(void)
{
    u32 zero = 0;

    SVC_CpuSet(&zero, &G_023c1310, SVC_CPUSET_FILL32(sizeof(G_023c1310) / 4));
    G_023c130c.lockID = (u16)OS_GetLockID();
}

// TRUE once the Game Pak that was there at boot has been pulled out.
int CTRDG_IsPulledOut(void)
{
    CTRDGModuleInfo *info;

    if (!CTRDGi_IsInsertedAtBoot())
        return 0;
    info = CTRDG_MODULE_INFO;
    if (!info->detectPullOut)
        CTRDG_IsExisting();
    info = CTRDG_MODULE_INFO;
    return info->detectPullOut;
}

// Checks the Game Pak seen at boot is still in the slot; latches the pulled-out bit if not.
int CTRDG_IsExisting(void)
{
    int result = 1;
    CTRDGLockByProc lock;
    CTRDGRomCycle cycle;
    CTRDGHeader *header = CTRDG_HEADER;
    CTRDGModuleInfo *info;

    if (!CTRDGi_IsInsertedAtBoot())
        return 0;
    info = CTRDG_MODULE_INFO;
    if (info->detectPullOut == 1)
        return 0;

    CTRDGi_LockByProcessor(G_023c130c.lockID, &lock);
    CTRDGi_ChangeLatestAccessCycle(&cycle);
    {
        u8 isRomCode = header->isRomCode;
        if ((isRomCode == CTRDG_IS_ROM_CODE && info->moduleID != header->moduleID)
            || (isRomCode != CTRDG_IS_ROM_CODE && info->moduleID != CTRDG_AGB_MODULE_ID)
            || (info->gameCode != header->gameCode && info->isAgbCartridge)) {
            info->detectPullOut = 1;
            result = 0;
        }
    }
    CTRDGi_RestoreAccessCycle(&cycle);
    CTRDGi_UnlockByProcessor(G_023c130c.lockID, &lock);
    return result;
}

#define reg_MI_EXMEMCNT (*(volatile u16 *)0x04000204)

// Saves the slot-2 timing fields of EXMEMCNT, then switches to the slowest
// timing (bits 2-3 = 3, bit 4 = 0). The masked values promote to int, so the
// field extractions are arithmetic shifts.
void CTRDGi_ChangeLatestAccessCycle(CTRDGRomCycle *saved)
{
    saved->c1 = (reg_MI_EXMEMCNT & 0xc) >> 2;
    saved->c2 = (reg_MI_EXMEMCNT & 0x10) >> 4;
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~0xc) | 0xc;
    reg_MI_EXMEMCNT = reg_MI_EXMEMCNT & ~0x10;
}

// Puts back the slot-2 timing saved by CTRDGi_ChangeLatestAccessCycle.
// The parameter is volatile and each field is read into a local before its
// read-modify-write; without either the loads move and the registers change.
void CTRDGi_RestoreAccessCycle(volatile CTRDGRomCycle *saved)
{
    int c1, c2;

    c1 = saved->c1;
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~0xc) | (c1 << 2);
    c2 = saved->c2;
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~0x10) | (c2 << 4);
}

#define HW_CTRDG_LOCK_BUF ((void *)0x02ffffe8)
#define OS_MAINP_LOCKED_FLAG 0x40
#define OS_LOCK_SUCCESS 0

// Takes the slot-2 bus for the ARM9, spinning until the ARM7 lets go of it.
// Returns with interrupts disabled.
void CTRDGi_LockByProcessor(u16 lockID, CTRDGLockByProc *info)
{
    for (;;) {
        info->irq = OS_DisableInterrupts();
        info->locked = OS_ReadOwnerOfLockWord(HW_CTRDG_LOCK_BUF) & OS_MAINP_LOCKED_FLAG;
        if (info->locked)
            break;
        if (OS_TryLockCartridge(lockID) == OS_LOCK_SUCCESS)
            break;
        OS_RestoreInterrupts(info->irq);
        SVC_WaitByLoop(1);
    }
}

// Releases the slot-2 lock unless the ARM9 already held it before
// CTRDGi_LockByProcessor, then restores interrupts.
void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info)
{
    if (!info->locked)
        OS_UnLockCartridge(lockID);
    OS_RestoreInterrupts(info->irq);
}

// Sends one word to the ARM7's Game Pak handler, retrying until the FIFO takes it.
void CTRDGi_SendtoPxi(u32 data)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_CTRDG, data, 0) != 0)
        SVC_WaitByLoop(1);
}

#define HW_PR3_SLOT2 8      // protection region 3 bit: the Game Pak area
#define OS_PR3_ACCESS_MASK 0xf000
#define OS_PR3_ACCESS_RW 0x1000
#define OS_PR3_ACCESS_RO 0x5000

// Turns Game Pak access on or off. Writable access goes with the caches and
// write buffer off for that region, so writes reach the cartridge at once.
void CTRDG_Enable(BOOL enable)
{
    u32 enabled = OS_DisableInterrupts();

    G_023c130c.accessEnabled = enable;
    if (CTRDGi_IsInsertedAtBoot()) {
        OS_SetDPermissionsForProtectionRegion(OS_PR3_ACCESS_MASK, enable ? OS_PR3_ACCESS_RW : OS_PR3_ACCESS_RO);
        if (enable) {
            DC_FlushAll();
            DC_WaitWriteBufferEmpty();
            OS_DisableICacheForProtectionRegion(HW_PR3_SLOT2);
            OS_DisableDCacheForProtectionRegion(HW_PR3_SLOT2);
            OS_DisableWriteBufferForProtectionRegion(HW_PR3_SLOT2);
        } else {
            OS_EnableICacheForProtectionRegion(HW_PR3_SLOT2);
            OS_EnableDCacheForProtectionRegion(HW_PR3_SLOT2);
            OS_EnableWriteBufferForProtectionRegion(HW_PR3_SLOT2);
        }
    }
    OS_RestoreInterrupts(enabled);
}
