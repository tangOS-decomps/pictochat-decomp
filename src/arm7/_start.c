// decomp: module=arm7 addr=0x022c0000 name=_start
// flags: -noThumb
// HAND-ASM PRIMITIVE: ARM7 crt0 entry. Switches CPU modes with msr to set up
// the IRQ, SVC and system stacks, which C cannot express.

extern void do_autoload(void);
extern void detect_main_memory_size(void);
extern unsigned int G_022c0234[];  /* crt0 module params (_start_ModuleParams) */
extern unsigned char Boot_CopyWords[];  /* end of the static image (SDK_STATIC_BSS_END) */
extern void FUN_037f800c(void);  /* main entry, Thumb, in WRAM */

asm void _start(void)
{
        // Disable interrupts (REG_IME = 0).
        mov     r12, #0x04000000
        str     r12, [r12, #0x208]

        // Clear ARM7 WRAM from the end of the static image (or its base) up to
        // the stack area at 0x0380ff00.
        ldr     r1, =Boot_CopyWords
        mov     r0, #0x03800000
        cmp     r0, r1
        movpl   r1, r0
        ldr     r2, =0x0380ff00
        mov     r0, #0
@clear_wram:
        cmp     r1, r2
        stmltia r1!, {r0}
        blt     @clear_wram

        // IRQ-mode stack, then SVC-mode stack, then system mode below both.
        mov     r0, #0x13
        msr     cpsr_c, r0
        ldr     sp, =0x0380ffc0
        mov     r0, #0x12
        msr     cpsr_c, r0
        ldr     r0, =0x0380ff80
        mov     sp, r0
        ldr     r1, =0x400
        sub     r1, r0, r1
        mov     r0, #0x1f
        msr     cpsr_fsxc, r0
        sub     sp, r1, #4

        bl      do_autoload

        // Clear the static BSS (module params fields 3 and 4: start, end).
        ldr     r0, =G_022c0234
        ldr     r1, [r0, #12]
        ldr     r2, [r0, #16]
        mov     r0, #0
@clear_bss:
        cmp     r1, r2
        strcc   r0, [r1], #4
        bcc     @clear_bss

        bl      detect_main_memory_size

        ldr     r1, =0x0380fffc
        ldr     r0, =0x037fbecc
        str     r0, [r1]
        ldr     r1, =FUN_037f800c
        ldr     lr, =0
        bx      r1
}
