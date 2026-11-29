//cpp
// decomp: module=unk_autoload_0 addr=0x02331148 name=OS_SaveContext
#include "include/os_thread.h"

extern "C" {

void CP_SaveContext(void *cpContext);     // CP_SaveContext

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

}
