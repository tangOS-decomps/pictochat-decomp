// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 8 (SoundBias) with the caller's level and delay.

#pragma thumb on
asm void SVC_SoundBias(void)
{
    swi 8
    bx lr
}
