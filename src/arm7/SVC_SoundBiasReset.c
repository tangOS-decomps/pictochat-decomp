// decomp: module=arm7 addr=0x022c3d56 name=SVC_SoundBiasReset
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 8 (SoundBias) lowering the bias, delay from the argument.

#pragma thumb on
asm void SVC_SoundBiasReset(void)
{
    add r1, r0, #0
    mov r0, #0
    swi 8
    bx lr
}
