// decomp: module=unk_autoload_0 addr=0x02331940 name=OSi_DebuggerExceptionHandler
#include "include/os_exception.h"
#include "include/nitro/os/context.h"
#include "include/nitro/os/exception.h"

// r0-r4, sp and lr of the faulting mode, kept while the handler decides.
extern u32 G_023c0a4c[7];

#pragma thumb off

// Exception entry used while a debugger is attached. Breakpoint instructions
// (Thumb 0xefff, 0xdefe, bkpt 0xbe00; ARM 0xe7ffffff, 0xe7fddefe, 0xe6000010)
// go straight to the debugger; any other abort or undefined instruction is
// shown first. The debugger's own handler runs last.
asm void OSi_DebuggerExceptionHandler(void)
{
    ldr r12, =G_023c0a4c
    stmia r12, {r0-r4, sp, lr}
    mrs r4, cpsr

    mrs r0, cpsr
    and r0, r0, #0x1f
    teq r0, #0x17
    beq display
    teq r0, #0x1b
    bne to_debugger

    bic r0, sp, #1
    ldr r1, [r0, #4]
    ldr r0, [r0, #0xc]
    tst r1, #0x20
    beq arm_code

    bic r0, r0, #1
    ldrh r0, [r0, #-2]
    ldr r1, =0xefff
    cmp r0, r1
    beq to_debugger
    ldr r1, =0xdefe
    cmp r0, r1
    beq to_debugger
    ldr r1, =0xbe00
    cmp r0, r1
    beq to_debugger
    b display

arm_code:
    bic r0, r0, #3
    ldr r0, [r0, #-4]
    ldr r1, =0xe7ffffff
    cmp r0, r1
    beq to_debugger
    ldr r1, =0xe7fddefe
    cmp r0, r1
    beq to_debugger
    ldr r1, =0xe6000010
    cmp r0, r1
    beq to_debugger
    b display

display:
    ldmia r12, {r0, r1}
    ldr r12, =0x02000000
    stmdb r12!, {r0-r3, sp, lr}
    and r0, sp, #1
    mov sp, r12
    bl OSi_GetAndDisplayContext
    ldmia sp!, {r0-r3, r12, lr}
    mov sp, r12

to_debugger:
    msr cpsr_fsxc, r4
    ldr r12, =G_023c0a4c
    ldmia r12, {r0-r4, sp, lr}
    ldr r12, =G_023c0a40
    ldr r12, [r12]
    cmp r12, #0
    bxne r12
    bx lr
}

#pragma thumb on

