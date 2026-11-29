//cpp
// decomp: module=unk_autoload_0 addr=0x02331b6c name=OSi_DisplayExContext
// CP15 MPU switches (named in their own files).
extern "C" unsigned int OS_EnableProtectionUnit(void);
extern "C" unsigned int OS_DisableProtectionUnit(void);

extern "C" unsigned char G_023c0a40[];
extern "C" unsigned char G_023c0a44[];
extern "C" unsigned char G_023c0a48[];
extern "C" unsigned char G_023c0a6c[];

// Runs the user exception handler (if any) in system mode on the faulting
// stack, with the MPU on, passing the saved context and the user's argument.
extern "C" asm void OSi_DisplayExContext(void)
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
