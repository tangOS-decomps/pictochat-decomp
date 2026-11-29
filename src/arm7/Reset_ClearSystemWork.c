// decomp: module=arm7 addr=0x022c0524 name=Reset_ClearSystemWork
// flags: -noThumb

// HAND-ASM PRIMITIVE: zeroes the halfword system-work fields at 0x0380ffc0.
// (+0, +2, +0xa..+0x20).

asm void Reset_ClearSystemWork(void)
{
        ldr     r2, =0x03810000
        sub     r1, r2, #0x40
        mov     r3, #0
        strh    r3, [r1]
        strh    r3, [r1, #2]
        strh    r3, [r1, #0xa]
        strh    r3, [r1, #0xc]
        strh    r3, [r1, #0xe]
        strh    r3, [r1, #0x10]
        strh    r3, [r1, #0x12]
        strh    r3, [r1, #0x14]
        strh    r3, [r1, #0x16]
        strh    r3, [r1, #0x18]
        strh    r3, [r1, #0x1a]
        strh    r3, [r1, #0x1c]
        strh    r3, [r1, #0x1e]
        strh    r3, [r1, #0x20]
        bx      lr
}
