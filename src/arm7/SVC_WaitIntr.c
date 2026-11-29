// decomp: module=arm7 addr=0x022c3d2c name=SVC_WaitIntr
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 4 (IntrWait) with r2 = 0 and ip = 0x04000000.

#pragma thumb on
asm void SVC_WaitIntr(void)
{
    ldr r2, [pc, #8]
    mov ip, r2
    mov r2, #0
    swi 4
    bx lr
    lsl r0, r0, #0
    dcd 0x04000000
}
