// decomp: module=arm7 addr=0x022c3d98 name=SVC_GetPitchTable
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0x1b (GetPitchTable). When the BIOS flag
// byte at 0x03ffffc8 has bit 2 set and bit 5 clear, the index is shifted
// down by 0x46a first. The pool words sit after SVC_GetVolumeTable,
// so the loads use explicit pc offsets.

#pragma thumb on
asm void SVC_GetPitchTable(void)
{
    ldr r3, [pc, #0x18]
    ldrb r2, [r3, #0]
    lsl r1, r2, #0x1e
    bcc @call
    lsl r1, r2, #0x1b
    bcs @call
    ldr r1, [pc, #0x10]
    sub r0, r0, r1
    @call:
    swi 0x1b
    lsl r0, r0, #0x10
    lsr r0, r0, #0x10
    bx lr
}
