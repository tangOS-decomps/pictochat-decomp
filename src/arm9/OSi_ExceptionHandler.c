// decomp: module=unk_autoload_0 addr=0x02331a64 name=OSi_ExceptionHandler
#include "include/os_exception.h"
#include "include/nitro/os/context.h"
#include "include/nitro/os/exception.h"

#pragma thumb off

// Exception entry: hand over to a debugger if one is attached, otherwise
// show the context for aborts and undefined instructions and stop there.
asm void OSi_ExceptionHandler(void)
{
    ldr r12, =G_023c0a40
    ldr r12, [r12]
    cmp r12, #0
    movne lr, pc
    bxne r12

    ldr r12, =0x02000000
    stmdb r12!, {r0-r3, sp, lr}
    and r0, sp, #1
    mov sp, r12

    mrs r1, cpsr
    and r1, r1, #0x1f
    teq r1, #0x17
    bne not_abort
    bl OSi_GetAndDisplayContext
    b halt
not_abort:
    teq r1, #0x1b
    bne halt
    bl OSi_GetAndDisplayContext

halt:
    ldr r12, =G_023c0a40
    ldr r12, [r12]
    cmp r12, #0
stop:
    beq stop
spin:
    mov r0, r0
    b spin

    ldmia sp!, {r0-r3, r12, lr}
    mov sp, r12
    bx lr
}

#pragma thumb on

