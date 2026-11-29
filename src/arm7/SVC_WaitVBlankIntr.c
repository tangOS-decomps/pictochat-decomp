// decomp: module=arm7 addr=0x022c3d3c name=SVC_WaitVBlankIntr
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 5 (VBlankIntrWait).

#pragma thumb on
asm void SVC_WaitVBlankIntr(void)
{
    mov r2, #0
    swi 5
    bx lr
}
