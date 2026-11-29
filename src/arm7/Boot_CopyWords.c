// decomp: module=arm7 addr=0x022c024c name=Boot_CopyWords
// flags: -noThumb

// HAND-ASM PRIMITIVE: word copy of `size` bytes from src to dst. This block is
// autoloaded to 0x0380f600; Boot_CopyRegions reaches it through the veneer at
// 0x022c029c.

asm void Boot_CopyWords(void *src, void *dst, unsigned int size)
{
        add     r12, r1, r2
@loop:
        cmp     r1, r12
        ldmltia r0!, {r2}
        stmltia r1!, {r2}
        blt     @loop
        bx      lr
}
