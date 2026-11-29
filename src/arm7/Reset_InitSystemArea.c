// decomp: module=arm7 addr=0x022c03a4 name=Reset_InitSystemArea
// flags: -noThumb

// HAND-ASM PRIMITIVE: clears the shared system areas at 0x02fff000, copies
// the 0x1000-byte block to 0x027ff000, rebuilds the IRQ/SVC/system stacks and
// clears the WRAM system work below 0x03810000.

extern void Reset_ClearRange(void *start, void *end);
/* One word before Boot_CopyWords: the zero word there runs as a no-op. */
extern void FUN_022c0248(void *src, void *dst, unsigned int size);
extern void Reset_ClearSystemWork(void);
asm void Reset_InitSystemArea(void)
{
        mov     r11, lr
        ldr     r2, =0x02fff000
        mov     r0, r2
        add     r1, r2, #0x800
        bl      Reset_ClearRange
        add     r0, r2, #0xd80
        add     r1, r0, #0x80
        bl      Reset_ClearRange
        add     r0, r2, #0xf80
        add     r1, r0, #0x80
        bl      Reset_ClearRange
        ldr     r0, =0x02fff000
        ldr     r1, =0x027ff000
        mov     r2, #0x1000
        bl      FUN_022c0248
        mov     r0, #0xd3
        msr     cpsr_fsxc, r0
        ldr     sp, =0x0380ffc0
        mov     lr, #0
        msr     spsr_fsxc, lr
        mov     r0, #0xd2
        msr     cpsr_fsxc, r0
        ldr     r2, =0x0380ff80
        mov     sp, r2
        mov     lr, #0
        msr     spsr_fsxc, lr
        mov     r0, #0xdf
        msr     cpsr_fsxc, r0
        mov     r1, #0x200
        sub     r1, r2, r1
        mov     sp, r1
        bl      Reset_ClearSystemWork
        ldr     r2, =0x03810000
        sub     r0, r2, #0x600
        sub     r1, r2, #0x40
        bl      Reset_ClearRange
        add     r0, r0, #0x20
        mov     r1, r2
        bl      Reset_ClearRange
        sub     r0, r2, #0xa00
        ldr     r1, =0x0380f6dc
        bl      Reset_ClearRange
        bx      r11
}
