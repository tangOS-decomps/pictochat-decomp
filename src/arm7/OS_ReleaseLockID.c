// decomp: module=arm7 addr=0x022c4c54 name=OS_ReleaseLockID
// flags: -noThumb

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
