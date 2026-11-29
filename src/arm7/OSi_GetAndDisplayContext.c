// decomp: module=arm7 addr=0x022c6040 name=OSi_GetAndDisplayContext
// flags: -noThumb

// HAND-ASM: saves the exception context, then shows it.

extern void OSi_SetExContext(void);
extern void OSi_DisplayExContext(void);

asm void OSi_GetAndDisplayContext(void)
{
        stmfd   sp!, {r0, lr}
        bl      OSi_SetExContext
        bl      OSi_DisplayExContext
        ldmfd   sp!, {r0, lr}
        bx      lr
}
