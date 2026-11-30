// flags: -O4,p
#include "include/os_spinlock.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/spinlock.h"
#include "include/nitro/os/systemCall.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/mi/swap.h"

extern int G_023c07c0;
#define sLockInitialized G_023c07c0

void OS_InitLock(void)
{
    OSLockWord *lockp = (OSLockWord *)HW_INIT_LOCK_BUF;

    if (sLockInitialized)
        return;
    sLockInitialized = 1;

    // Take the init lock with the ID just below ours and wait for the ARM7
    // to finish its side.
    lockp->lockFlag = 0;
    (void)OS_LockByWord(OS_MAINP_LOCK_ID - 1, lockp, NULL);
    while (lockp->extension != 0) {
        SVC_WaitByLoop(0x400);
    }

    ((u32 *)HW_LOCK_ID_FLAG_MAIN)[0] = 0xffffffff;
    ((u32 *)HW_LOCK_ID_FLAG_MAIN)[1] = 0xffff0000;
    MIi_CpuClear32(0, (void *)HW_SHARED_LOCK_BUF, HW_CTRDG_LOCK_BUF - HW_SHARED_LOCK_BUF);

    // Hand the card and cartridge buses to the ARM7.
    reg_MI_EXMEMCNT |= REG_MI_EXMEMCNT_CP_MASK;
    reg_MI_EXMEMCNT |= REG_MI_EXMEMCNT_MP_MASK;

    (void)OS_UnlockByWord(OS_MAINP_LOCK_ID - 1, lockp, NULL);
    (void)OS_LockByWord(OS_MAINP_LOCK_ID, lockp, NULL);
}

s32 OSi_DoLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq)
{
    s32 lastLockFlag;

    while ((lastLockFlag = OSi_DoTryLockForWord(lockID, lockp, ctrlFuncp, disableFiq)) > 0) {
        SVC_WaitByLoop(0x400);
    }
    return lastLockFlag;
}

s32 OS_LockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void))
{
    return OSi_DoLockByWord(lockID, lockp, ctrlFuncp, 0);
}

s32 OSi_DoUnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq)
{
    u32 enabled;

    if (lockID != lockp->ownerID)
        return OS_UNLOCK_ERROR;

    if (disableFiq)
        enabled = OS_DisableInterrupts_IrqAndFiq();
    else
        enabled = OS_DisableInterrupts();

    lockp->ownerID = OS_UNLOCK_ID;
    if (ctrlFuncp)
        ctrlFuncp();
    lockp->lockFlag = OS_UNLOCK_ID;

    if (disableFiq)
        (void)OS_RestoreInterrupts_IrqAndFiq(enabled);
    else
        (void)OS_RestoreInterrupts(enabled);

    return OS_UNLOCK_SUCCESS;
}

s32 OS_UnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void))
{
    return OSi_DoUnlockByWord(lockID, lockp, ctrlFuncp, 0);
}

// Old spelling of OS_UnlockByWord, kept by the SDK for compatibility.
s32 OS_UnLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void))
{
    return OSi_DoUnlockByWord(lockID, lockp, ctrlFuncp, 0);
}

s32 OSi_DoTryLockForWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq)
{
    s32 lastLockFlag;
    u32 enabled;

    if (disableFiq)
        enabled = OS_DisableInterrupts_IrqAndFiq();
    else
        enabled = OS_DisableInterrupts();

    lastLockFlag = (s32)MI_SwapWord(lockID, &lockp->lockFlag);
    if (lastLockFlag == OS_UNLOCK_ID) {
        if (ctrlFuncp)
            ctrlFuncp();
        lockp->ownerID = lockID;
    }

    if (disableFiq)
        (void)OS_RestoreInterrupts_IrqAndFiq(enabled);
    else
        (void)OS_RestoreInterrupts(enabled);

    return lastLockFlag;
}

s32 OS_TryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void))
{
    return OSi_DoTryLockForWord(lockID, lockp, ctrlFuncp, 0);
}

s32 OS_UnlockCartridge(u16 lockID)
{
    return OSi_DoUnlockByWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, OSi_FreeCartridgeBus, 1);
}

// File name carries the address: OS_UnlockCartridge.c differs only in case.

// Old spelling kept by the SDK as a jump to OS_UnlockCartridge.
asm s32 OS_UnLockCartridge(u16 lockID)
{
    ldr r1, =OS_UnlockCartridge
    bx r1
}

s32 OS_TryLockCartridge(u16 lockID)
{
    return OSi_DoTryLockForWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, OSi_AllocateCartridgeBus, 1);
}

#define EXMEMCNT_CARTRIDGE_ARM7 0x0080

void OSi_AllocateCartridgeBus(void)
{
    reg_MI_EXMEMCNT = (u16)(reg_MI_EXMEMCNT & ~EXMEMCNT_CARTRIDGE_ARM7);
}

void OSi_FreeCartridgeBus(void)
{
    reg_MI_EXMEMCNT |= EXMEMCNT_CARTRIDGE_ARM7;
}

s32 OS_UnlockCard(u16 lockID)
{
    return OS_UnlockByWord(lockID, (OSLockWord *)HW_CARD_LOCK_BUF, OSi_FreeCardBus);
}

s32 OS_TryLockCard(u16 lockID)
{
    return OS_TryLockByWord(lockID, (OSLockWord *)HW_CARD_LOCK_BUF, OSi_AllocateCardBus);
}

#define EXMEMCNT_CARD_ARM7 0x0800

void OSi_AllocateCardBus(void)
{
    reg_MI_EXMEMCNT &= ~EXMEMCNT_CARD_ARM7;
}

void OSi_FreeCardBus(void)
{
    reg_MI_EXMEMCNT |= EXMEMCNT_CARD_ARM7;
}

u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp)
{
    return lockp->ownerID;
}

#pragma push
#define OS_MAINP_LOCK_ID_START 0x40
#define OS_LOCK_ID_ERROR (-3)

#pragma thumb off

// Hands out the lowest free lock ID (0x40-0x7f) from the two ARM9 flag
// words, clearing its bit; OS_LOCK_ID_ERROR when all are taken.
asm s32 OS_GetLockID(void)
{
    ldr r3, =HW_LOCK_ID_FLAG_MAIN
    ldr r1, [r3, #0]
    clz r2, r1
    cmp r2, #32
    movne r0, #OS_MAINP_LOCK_ID_START
    bne @found

    add r3, r3, #4
    ldr r1, [r3, #0]
    clz r2, r1
    cmp r2, #32
    ldr r0, =OS_LOCK_ID_ERROR
    bxeq lr
    mov r0, #OS_MAINP_LOCK_ID_START + 32

@found:
    add r0, r0, r2
    mov r1, #0x80000000
    mov r1, r1, lsr r2
    ldr r2, [r3, #0]
    bic r2, r2, r1
    str r2, [r3, #0]
    bx lr
}

#pragma thumb on
#pragma pop
