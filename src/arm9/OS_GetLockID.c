// decomp: module=unk_autoload_0 addr=0x02330aa4 name=OS_GetLockID
#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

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

