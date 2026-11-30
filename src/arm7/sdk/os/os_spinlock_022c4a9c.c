// flags: -O4,s -noThumb
#include "include/nitro/mi/swap.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/spinlock.h"
#include "include/os_wram_arm7.h"

s32 OSi_DoTryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq)
{
    u32 state;
    s32 lastLockFlag;

    if (disableFiq)
        state = OS_DisableInterrupts_IrqAndFiq();
    else
        state = OS_DisableInterrupts();

    lastLockFlag = (s32)MI_SwapWord(lockID, &lockp->lockFlag);
    if (!lastLockFlag) {
        if (ctrlFuncp)
            ctrlFuncp();
        lockp->ownerID = lockID;
    }

    if (disableFiq)
        OS_RestoreInterrupts_IrqAndFiq(state);
    else
        OS_RestoreInterrupts(state);
    return lastLockFlag;
}

// Spins on the cartridge lock word (FIQ disabled while trying) until it is
// taken, waiting 0x400 BIOS loops between tries. Returns the last result.

s32 OS_LockCartridge(u16 lockID)
{
    s32 lastLockFlag;
    while ((lastLockFlag = OSi_DoTryLockByWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, FUN_037fc63c, TRUE)) > 0) {
        FUN_022c49bc(0x400);
    }
    return lastLockFlag;
}

// Releases the cartridge lock word (0x02ffffe8) with FIQ disabled.

// WRAM copies of OSi_DoUnlockByWord and OSi_FreeCartridgeBus.

s32 OS_UnlockCartridge(u16 lockID)
{
    return FUN_037fc4a0(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, FUN_037fc640, TRUE);
}

// HAND-ASM PRIMITIVE: old spelling of OS_UnlockCartridge, a tail jump
// through r1 to its WRAM run address. (File name carries the address
// because OS_UnlockCartridge.c differs only in case.)

asm s32 OS_UnLockCartridge(u16 lockID)
{
        ldr     r1, =FUN_037fc5f0
        bx      r1
}

// Tries once to take the cartridge lock word (0x02ffffe8) with FIQ disabled.

// WRAM copies of OSi_DoTryLockByWord and OSi_AllocateCartridgeBus.

s32 OS_TryLockCartridge(u16 lockID)
{
    return FUN_037fc52c(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, FUN_037fc63c, TRUE);
}

// Cartridge-lock hook; the ARM7 has nothing to switch.

void OSi_AllocateCartridgeBus(void)
{
}

// Cartridge-unlock hook; the ARM7 has nothing to switch.

void OSi_FreeCartridgeBus(void)
{
}

u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp)
{
    return lockp->ownerID;
}

// HAND-ASM PRIMITIVE: takes the first free lock ID from the two flag words
// at 0x02ffffb8 (0x80.. from the first, 0xa0.. from the second) and returns
// it, or -3 when none is left.

asm s32 OS_GetLockID(void)
{
        ldr     r3, =0x02ffffb8
        ldr     r1, [r3]
        mov     r2, #0
        mov     r0, #0x80000000
@scan1:
        tst     r1, r0
        bne     @found1
        add     r2, r2, #1
        cmp     r2, #32
        beq     @found1
        mov     r0, r0, lsr #1
        b       @scan1
@found1:
        cmp     r2, #32
        movne   r0, #0x80
        bne     @take
        add     r3, r3, #4
        ldr     r1, [r3]
        mov     r2, #0
        mov     r0, #0x80000000
@scan2:
        tst     r1, r0
        bne     @found2
        add     r2, r2, #1
        cmp     r2, #32
        beq     @found2
        mov     r0, r0, lsr #1
        b       @scan2
@found2:
        cmp     r2, #32
        ldr     r0, =0xfffffffd
        bxeq    lr
        mov     r0, #0xa0
@take:
        add     r0, r0, r2
        mov     r1, #0x80000000
        mov     r1, r1, lsr r2
        ldr     r2, [r3]
        bic     r2, r2, r1
        str     r2, [r3]
        bx      lr
}

// HAND-ASM PRIMITIVE: gives a lock ID back to its flag word at 0x02ffffb8.

asm void OS_ReleaseLockID(void)
{
        ldr     r3, =0x02ffffb8
        cmp     r0, #0xa0
        addpl   r3, r3, #4
        subpl   r0, r0, #0xa0
        submi   r0, r0, #0x80
        mov     r1, #0x80000000
        mov     r1, r1, lsr r0
        ldr     r2, [r3]
        orr     r2, r2, r1
        str     r2, [r3]
        bx      lr
}
