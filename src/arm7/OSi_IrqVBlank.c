// decomp: module=arm7 addr=0x022c46c4 name=OSi_IrqVBlank
// flags: -O4,s -noThumb

// V-blank interrupt entry: bumps the V-blank counter at 0x02fffc3c, runs the
// V-blank callback slot of OSi_IrqCallbackInfo (G_03804ef4[8]) and sets the
// V-blank bit of the IRQ check flag.

typedef struct OSIrqCallbackInfo {
    void (*func)(void);
    unsigned int enable;
    void *arg;
} OSIrqCallbackInfo;

extern OSIrqCallbackInfo G_03804ef4[];

void OSi_IrqVBlank(void)
{
    void (*func)(void);
    func = G_03804ef4[8].func;
    (*(unsigned int *)0x02fffc3c)++;
    if (func != 0)
        func();
    *(volatile unsigned int *)0x0380fff8 |= 1;
}
