// decomp: module=arm7 addr=0x022c0468 name=Reset_DoBoot
// flags: -noThumb

// HAND-ASM PRIMITIVE: the reset handshake. Steps the PXI sync value with the
// ARM9 (2, 1, 0), clearing memory and system areas between steps, then
// clears r0-r10 and jumps to the ARM7 entry in the ROM header (0x02fffe34).

extern void Reset_ClearMemory(void);
extern void Reset_InitSystemArea(void);
extern void Reset_CallR1(void);
extern void FUN_0380f67c(void);
asm void Reset_DoBoot(void)
{
        ldr     r1, =0x04000180
        mov     r0, #0x200
        strh    r0, [r1]
@wait1:
        ldrh    r0, [r1]
        and     r0, r0, #0xf
        cmp     r0, #2
        bne     @wait1
        bl      Reset_ClearMemory
        ldr     r1, =FUN_0380f67c
        bl      Reset_CallR1
        ldr     r1, =0x04000180
        mov     r0, #0x100
        strh    r0, [r1]
@wait2:
        ldrh    r0, [r1]
        and     r0, r0, #0xf
        cmp     r0, #1
        bne     @wait2
        bl      Reset_InitSystemArea
        ldr     r1, =0x04000180
        mov     r0, #0
        strh    r0, [r1]
@wait3:
        ldrh    r0, [r1]
        cmp     r0, #1
        beq     @wait3
        ldr     r3, =0x03000000
        ldr     r12, [r3, #-0x1cc]
        mov     lr, r12
        mov     r11, #0x04000000
        ldmdb   r11, {r0-r10}
        mov     r11, #0
        bx      r12
}
