// decomp: module=main addr=0x02000dfc name=do_autoload
// Walk the autoload table: copy each block to its load address, zero its BSS, and
// flush that range from the data cache.
extern unsigned long _start_ModuleParams[];
extern void _start_AutoloadDoneCallback(void);

asm void do_autoload(void)
{
    ldr     r0, =_start_ModuleParams
    ldr     r1, [r0]
    ldr     r2, [r0, #4]
    ldr     r3, [r0, #8]
next_block:
    cmp     r1, r2
    beq     done
    ldr     r5, [r1], #4
    ldr     r7, [r1], #4
    add     r6, r5, r7
    mov     r4, r5
copy:
    cmp     r4, r6
    ldrmi   r7, [r3], #4
    strmi   r7, [r4], #4
    bmi     copy
    ldr     r7, [r1], #4
    add     r6, r4, r7
    mov     r7, #0
clear:
    cmp     r4, r6
    strlo   r7, [r4], #4
    blo     clear
    bic     r4, r5, #0x1f
flush:
    mcr     p15, 0, r7, c7, c10, 4
    mcr     p15, 0, r4, c7, c5, 1
    mcr     p15, 0, r4, c7, c14, 1
    add     r4, r4, #0x20
    cmp     r4, r6
    blt     flush
    b       next_block
done:
    b       _start_AutoloadDoneCallback
}
