// decomp: module=arm7 addr=0x022c04f4 name=Reset_ClearRange
// flags: -noThumb

// HAND-ASM PRIMITIVE: zeroes [start, end) 32 bytes at a time with r3-r10
// (no registers are saved; only the reset path calls it).

asm void Reset_ClearRange(void *start, void *end)
{
        mov     r3, #0
        mov     r4, r3
        mov     r5, r3
        mov     r6, r3
        mov     r7, r3
        mov     r8, r3
        mov     r9, r3
        mov     r10, r3
@loop:
        cmp     r0, r1
        stmltia r0!, {r3-r10}
        blt     @loop
        bx      lr
}
