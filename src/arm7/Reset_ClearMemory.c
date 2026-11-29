// decomp: module=arm7 addr=0x022c0324 name=Reset_ClearMemory
// flags: -noThumb

// HAND-ASM PRIMITIVE: clears the ARM7 main-RAM and WRAM areas and, unless this
// is a download-play boot, reloads the ARM7 image named in the ROM header
// (0x02fffe38/0x02fffe3c) to the address saved at 0x02fff860.

extern void Reset_ClearRange(void *start, void *end);
/* One word before Boot_CopyWords: the zero word there runs as a no-op. */
extern void FUN_022c0248(void *src, void *dst, unsigned int size);
asm void Reset_ClearMemory(void)
{
        mov     r11, lr
        ldr     r0, =0x02300000
        ldr     r1, =0x023fe800
        bl      Reset_ClearRange
        ldr     r0, =0x037f8000
        ldr     r1, =0x0380f600
        bl      Reset_ClearRange
        ldr     r3, =0x02fffc40
        ldrh    r1, [r3]
        cmp     r1, #2
        beq     @done
        ldr     r3, =0x02fff860
        ldr     r1, [r3]
        cmp     r1, #0
        beq     @done
        ldr     r3, =0x02fffe00
        ldr     r0, [r3, #0x38]
        ldr     r2, [r3, #0x3c]
        str     r1, [r3, #0x38]
        bl      FUN_022c0248
        ldr     r0, =0x022c0000
        add     r1, r0, #0x40000
        bl      Reset_ClearRange
@done:
        bx      r11
}
