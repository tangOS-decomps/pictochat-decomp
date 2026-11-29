// decomp: module=arm7 addr=0x022c0bc8 name=Main_GetBootProcs
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0x1d (GetBootProcs); stores the three
// returned pointers XOR-scrambled with the key word at 0x03804318+0x34.

#pragma thumb on
asm void Main_GetBootProcs(void)
{
    swi 0x1d
    nop
    ldr r2, =0x03804318
    ldr r2, [r2, #0x34]
    eor r1, r2
    ldr r2, =0x038049f0
    str r1, [r2]
    eor r1, r0
    ldr r2, =0x038049ec
    str r1, [r2]
    eor r1, r3
    ldr r2, =0x038049f4
    str r1, [r2]
    bx lr
}
