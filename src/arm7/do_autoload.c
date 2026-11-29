// decomp: module=arm7 addr=0x022c00c0 name=do_autoload
// flags: -noThumb
// HAND-ASM PRIMITIVE: crt0 autoload copier. Uses r4-r7 without saving them and
// places its literal pool between the final branch and the return.

extern unsigned int G_022c0234[];  /* crt0 module params (_start_ModuleParams) */

// Module params [0..2]: autoload list start, list end, source data.
// Each list entry is { dest, copy size, bss size }.
asm void do_autoload(void)
{
        ldr     r0, [pc, #0x4c]
        ldr     r1, [r0, #0]
        ldr     r2, [r0, #4]
        ldr     r3, [r0, #8]
@next_entry:
        cmp     r1, r2
        beq     @done
        ldr     r4, [r1], #4
        ldr     r5, [r1], #4
        add     r6, r4, r5
@copy:
        cmp     r4, r6
        ldrmi   r7, [r3], #4
        strmi   r7, [r4], #4
        bmi     @copy
        ldr     r5, [r1], #4
        add     r6, r4, r5
        mov     r7, #0
@clear:
        cmp     r4, r6
        strcc   r7, [r4], #4
        bcc     @clear
        beq     @next_entry
@done:
        b       @return
        DCD     G_022c0234
@return:
        bx      lr
}
