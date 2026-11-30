// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0xf (IsDebugger: main memory expanded check).

#pragma thumb on
asm void SVC_IsMmemExpanded(void)
{
    swi 0xf
    bx lr
}
