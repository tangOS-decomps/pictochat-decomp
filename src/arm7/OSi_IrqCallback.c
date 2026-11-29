// decomp: module=arm7 addr=0x022c45b8 name=OSi_IrqCallback
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"

typedef struct OSIrqCallbackInfo {
    void (*func)(void *arg);
    unsigned int enable;
    void *arg;
} OSIrqCallbackInfo;

extern OSIrqCallbackInfo G_03804ef4[];        /* OSi_IrqCallbackInfo */
extern const unsigned short G_038048cc[];     /* OSi_IrqCallbackInfoIndex */
extern unsigned int OS_DisableIrqMask(unsigned int mask);

void OSi_IrqCallback(int index)
{
    unsigned int imask = 1UL << G_038048cc[index];
    void (*callback)(void *) = G_03804ef4[index].func;
    unsigned int enable = G_03804ef4[index].enable;

    G_03804ef4[index].func = 0;
    if (callback)
        callback(G_03804ef4[index].arg);

    *(volatile unsigned int *)0x0380fff8 |= imask;
    if (!enable)
        OS_DisableIrqMask(imask);
}
