// decomp: module=unk_autoload_0 addr=0x023310dc name=OS_InitContext
#include "include/os_thread.h"
#include "include/nitro/os/context.h"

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

