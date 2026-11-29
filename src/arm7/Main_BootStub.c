// decomp: module=arm7 addr=0x022c0d68 name=Main_BootStub
// flags: -O4,s -noThumb

// HAND-ASM PRIMITIVE: position-independent stub that Main_PatchBootEntry
// copies to 0x02fff81c. It copies the five staged patch words to the saved
// target with BIOS CpuSet and jumps to the real ARM7 entry.

asm void Main_BootStub(void)
{
    sub r0, pc, #0x24
    ldr r1, [pc, #-0x14]
    mov r2, #5
    swi 0xc0000
    ldr ip, [pc, #-0x1c]
    mov lr, ip
    mov r0, #0
    mov r1, r0
    mov r2, r0
    bx ip
}
