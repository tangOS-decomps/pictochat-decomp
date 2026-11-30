// flags: -O4,p -noThumb
#include "include/os_exception.h"
#include "include/nitro/os/exception.h"
#include "include/nitro/os/context.h"
#include "include/nds/types.h"
#include "include/nitro/os/protectionRegion.h"

#pragma push
#pragma thumb on
void OS_InitException(void)
{
    u32 vector = HW_EXCP_VECTOR_MAIN;

    // Keep a debugger's handler if it has hooked the vector already.
    if (vector < OSi_DEBUGGER_HANDLER_LO || vector >= OSi_DEBUGGER_HANDLER_HI)
        vector = 0;
    OSi_DebuggerHandler = vector;

    if (!OSi_DebuggerHandler) {
        u32 *vectorSlot = &HW_EXCP_VECTOR_MAIN;
        *vectorSlot = (u32)OSi_ExceptionHandler;
        *(u32 *)((u32)vectorSlot & HW_EXCP_VECTOR_BUF_MASK) = (u32)OSi_ExceptionHandler;
    }
    OSi_UserExceptionHandler = NULL;
}
#pragma pop

#pragma push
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
#pragma pop

#pragma push
#pragma thumb on
// With a debugger attached, routes exceptions through the SDK handler first
// so the user handler still runs.
void OS_EnableUserExceptionHandlerOnDebugger(void)
{
    if (OSi_DebuggerHandler)
        HW_EXCP_VECTOR_MAIN = (u32)OSi_DebuggerExceptionHandler;
}
#pragma pop

#pragma push
#pragma thumb on
void OS_SetUserExceptionHandler(OSExceptionHandler handler, void *arg)
{
    OSi_UserExceptionHandler = handler;
    OSi_UserExceptionHandlerArg = arg;
}
#pragma pop

#pragma push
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
#pragma pop

#pragma push
#pragma thumb off

// Hand-written: r0 is saved across both calls with lr.
asm void OSi_GetAndDisplayContext(void)
{
    stmfd sp!, {r0, lr}
    bl OSi_SetExContext
    bl OSi_DisplayExContext
    ldmfd sp!, {r0, lr}
    bx lr
}
#pragma pop

// Exception context buffer (OSi_ExContext).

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

// CP15 MPU switches (named in their own files).

// Runs the user exception handler (if any) in system mode on the faulting
// stack, with the MPU on, passing the saved context and the user's argument.
asm void OSi_DisplayExContext(void)
{
    stmfd sp!, {r3, lr}
    ldr r0, =G_023c0a40
    ldr r0, [r0, #8]
    cmp r0, #0
    ldmeqfd sp!, {r3, pc}

    mrs r2, cpsr
    mov r0, sp
    ldr r1, =0x9f
    msr cpsr_cxsf, r1
    mov r1, sp
    mov sp, r0
    stmfd sp!, {r1, r2}
    bl OS_EnableProtectionUnit

    ldr r0, =G_023c0a6c
    ldr r1, =G_023c0a44
    ldr r1, [r1]
    ldr r12, =G_023c0a48
    ldr r12, [r12]
    ldr lr, =@handler_done
    bx r12
@handler_done:
    bl OS_DisableProtectionUnit
    ldmfd sp!, {r1, r2}
    mov sp, r1
    msr cpsr_cxsf, r2
    ldmfd sp!, {r3, pc}
}
