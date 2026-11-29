// decomp: module=arm7 addr=0x022c4bbc name=OS_GetLockID
// flags: -noThumb
#include "include/nitro/os/spinlock.h"

// HAND-ASM PRIMITIVE: takes the first free lock ID from the two flag words
// at 0x02ffffb8 (0x80.. from the first, 0xa0.. from the second) and returns
// it, or -3 when none is left.

asm void OS_GetLockID(void)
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
