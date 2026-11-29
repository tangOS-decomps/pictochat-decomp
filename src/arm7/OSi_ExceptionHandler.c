// decomp: module=arm7 addr=0x022c5fcc name=OSi_ExceptionHandler
// flags: -noThumb
#include "include/nitro/os/context.h"
#include "include/nitro/os/exception.h"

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
