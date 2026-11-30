// flags: -O4,p -noThumb
#include "include/os_thread.h"
#include "include/nitro/os/context.h"
#include "include/nitro/cp/context.h"

#pragma push
#pragma thumb off

// Sets up a context so that loading it starts newpc (ARM or Thumb, by its
// low bit) in system mode, with the SVC stack at newsp and the thread stack
// just below it, 8-byte aligned. Every general register starts at zero.
asm void OS_InitContext(OSContext *context, void (*newpc)(void *), void *newsp)
{
    add r1, r1, #4
    str r1, [r0, #0x40]         // pc_plus4
    str r2, [r0, #0x44]         // sp_svc
    sub r2, r2, #0x40           // below the SVC stack
    tst r2, #4
    subne r2, r2, #4
    str r2, [r0, #0x38]         // sp
    ands r1, r1, #1
    movne r1, #0x3f             // system mode, Thumb
    moveq r1, #0x1f             // system mode, ARM
    str r1, [r0, #0]            // cpsr
    mov r1, #0
    str r1, [r0, #0x04]
    str r1, [r0, #0x08]
    str r1, [r0, #0x0c]
    str r1, [r0, #0x10]
    str r1, [r0, #0x14]
    str r1, [r0, #0x18]
    str r1, [r0, #0x1c]
    str r1, [r0, #0x20]
    str r1, [r0, #0x24]
    str r1, [r0, #0x28]
    str r1, [r0, #0x2c]
    str r1, [r0, #0x30]
    str r1, [r0, #0x34]
    str r1, [r0, #0x3c]         // lr
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

// Saves the calling thread's registers. Returns 0 when saving and 1 when the
// context is later loaded again (r0 is stored as 1, the resume pc is the
// final "return 0").
asm int OS_SaveContext(OSContext *context)
{
    stmfd sp!, {r0, lr}
    add r0, r0, #0x48           // divider/sqrt unit state
    ldr r1, =CP_SaveContext
    blx r1
    ldmfd sp!, {r0, lr}

    add r1, r0, #0
    mrs r2, cpsr
    str r2, [r1], #4
    mov r0, #0xd3               // SVC mode, IRQ and FIQ off
    msr cpsr_c, r0
    str sp, [r1, #0x40]         // sp_svc
    msr cpsr_c, r2
    mov r0, #1
    stmia r1, {r0-r14}
    add r0, pc, #8
    str r0, [r1, #0x3c]         // pc_plus4
    mov r0, #0
    bx lr
}

#pragma thumb on
#pragma pop

asm void OS_LoadContext(OSContext *context)
{
    stmfd sp!, {r0, lr}
    add r0, r0, #0x48
    ldr r1, [pc, #0x30]
    blx r1
    ldmfd sp!, {r0, lr}
    mrs r1, cpsr
    bic r1, r1, #0x1f
    orr r1, r1, #0xd3
    msr cpsr_c, r1
    ldr r1, [r0], #4
    msr spsr_fsxc, r1
    ldr sp, [r0, #0x40]
    ldr lr, [r0, #0x3c]
    ldmia r0, {r0-lr}^
    mov r0, r0
    subs pc, lr, #4
    DCD 0x02338AC8
}
