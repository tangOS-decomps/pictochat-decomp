// flags: -O4,p -noThumb
#include "include/nitro/os/exception.h"
#include "include/os_wram_arm7.h"
#include "include/nitro/os/context.h"

// Picks up the handoff pointer left at 0x02fffd9c, keeping it only when it
// points inside the 0x02600000-0x02800000 window; otherwise falls back to the
// built-in handler. Clears the ready flag on the way out.

extern unsigned int G_0380518c[];

void OS_InitException(void)
{
    unsigned int v;

    v = *(unsigned int *)0x02fffd9c;
    if (v < 0x2600000 || v >= 0x2800000) {
        v = 0;
    }
    G_0380518c[2] = v;
    if (v == 0) {
        *(void **)0x0380ffdc = (void *)FUN_037fda5c;
    }
    G_0380518c[0] = 0;
}

// HAND-ASM: exception entry. Hands off to the debugger hook if one is set, otherwise
// switches to the exception stack, records and reports the context for abort and
// undefined-instruction modes, then hangs.

extern unsigned int G_03805194[];
extern unsigned int G_03806000[];

asm void OSi_ExceptionHandler(void)
{
        ldr     ip, =G_03805194
        ldr     ip, [ip]
        cmp     ip, #0
        movne   lr, pc
        bxne    ip
        ldr     ip, =G_03806000
        stmdb   ip!, {r0-r3, sp, lr}
        and     r0, sp, #1
        mov     sp, ip
        mrs     r1, cpsr
        and     r1, r1, #0x1f
        teq     r1, #0x17
        bne     @check_undef
        bl      OSi_GetAndDisplayContext
        b       @tail
@check_undef:
        teq     r1, #0x1b
        bne     @tail
        bl      OSi_GetAndDisplayContext
@tail:
        ldr     ip, =G_03805194
        ldr     ip, [ip]
        cmp     ip, #0
@hang:
        beq     @hang
@spin:
        mov     r0, r0
        b       @spin
        ldmia   sp!, {r0-r3, ip, lr}
        mov     sp, ip
        bx      lr
}

// HAND-ASM: saves the exception context, then shows it.

asm void OSi_GetAndDisplayContext(void)
{
        stmfd   sp!, {r0, lr}
        bl      OSi_SetExContext
        bl      OSi_DisplayExContext
        ldmfd   sp!, {r0, lr}
        bx      lr
}

// HAND-ASM: fills the exception context block at 0x03805198 from the registers
// saved on the exception stack (ip) and the banked sp/lr of the faulting mode.

extern unsigned int G_03805198[];

asm void OSi_SetExContext(void)
{
        ldr     r1, =G_03805198
        str     r0, [r1, #0x50]
        ldr     r0, [ip]
        str     r0, [r1, #4]
        ldr     r0, [ip, #4]
        str     r0, [r1, #8]
        ldr     r0, [ip, #8]
        str     r0, [r1, #0xc]
        ldr     r0, [ip, #0xc]
        str     r0, [r1, #0x10]
        ldr     r2, [ip, #0x10]
        bic     r2, r2, #1
        add     r0, r1, #0x14
        stmia   r0, {r4-r11}
        mov     r0, #0
        str     r0, [r1, #0x48]
        ldr     r3, [r2]
        str     r3, [r1]
        ldr     r0, [r2, #4]
        str     r0, [r1, #0x34]
        ldr     r0, [r2, #8]
        str     r0, [r1, #0x40]
        mrs     r0, cpsr
        orr     r3, r3, #0x80
        bic     r3, r3, #0x20
        msr     cpsr_fsxc, r3
        str     sp, [r1, #0x38]
        str     lr, [r1, #0x3c]
        mrs     r2, spsr
        msr     cpsr_fsxc, r0
        bx      lr
}

// HAND-ASM: if a user exception handler is set, calls it in system mode with the
// context block and the user argument.

extern unsigned int D_0380518c[];
extern unsigned int G_03805190[];
extern void L_037fdbb0(void);  /* WRAM address of the ldmfd right after bx ip */

asm void OSi_DisplayExContext(void)
{
        stmfd   sp!, {r3, lr}
        ldr     r0, =G_0380518c
        ldr     r0, [r0]
        cmp     r0, #0
        beq     @done
        mrs     r2, cpsr
        mov     r0, sp
        ldr     r1, =0x9f
        msr     cpsr_fsxc, r1
        mov     r1, sp
        mov     sp, r0
        stmfd   sp!, {r1, r2}
        ldr     r0, =G_03805198
        ldr     r1, =G_03805190
        ldr     r1, [r1]
        ldr     ip, =D_0380518c
        ldr     ip, [ip]
        ldr     lr, =L_037fdbb0
        bx      ip
        ldmfd   sp!, {r1, r2}
        mov     sp, r1
        msr     cpsr_fsxc, r2
@done:
        ldmfd   sp!, {r3, lr}
        bx      lr
}
