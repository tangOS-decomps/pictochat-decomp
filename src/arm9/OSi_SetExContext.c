// decomp: module=unk_autoload_0 addr=0x02331aec name=OSi_SetExContext
// Exception context buffer (OSi_ExContext).
#include "include/nitro/os/context.h"

extern unsigned char G_023c0a6c[];

// Called from the exception entry with r12 pointing at the registers the
// BIOS pushed and r0 holding the exception's CP15 status: copies the
// registers, cpsr, the saved stack and link registers of the faulting mode
// and the r4-r11 still live in the CPU into the context buffer.
asm void OSi_SetExContext(void)
{
    ldr r1, =G_023c0a6c
    str r0, [r1, #0x6c]

    ldr r0, [r12, #0]
    str r0, [r1, #4]
    ldr r0, [r12, #4]
    str r0, [r1, #8]
    ldr r0, [r12, #8]
    str r0, [r1, #0xc]
    ldr r0, [r12, #0xc]
    str r0, [r1, #0x10]
    ldr r2, [r12, #0x10]
    bic r2, r2, #1
    add r0, r1, #0x14
    stmia r0, {r4-r11}

    ldr r0, [r2, #0]
    str r0, [r1, #0x64]
    ldr r3, [r2, #4]
    str r3, [r1, #0]
    ldr r0, [r2, #8]
    str r0, [r1, #0x34]
    ldr r0, [r2, #0xc]
    str r0, [r1, #0x40]

    mrs r0, cpsr
    orr r3, r3, #0x80
    bic r3, r3, #0x20
    msr cpsr_fsxc, r3
    str sp, [r1, #0x38]
    str lr, [r1, #0x3c]
    mrs r2, spsr
    msr cpsr_fsxc, r0
    bx lr
}
