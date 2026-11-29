// decomp: module=arm7 addr=0x022c46c4 name=OSi_IrqVBlank
// flags: -O4,s -noThumb
#include "include/os_irq.h"

// V-blank interrupt entry: bumps the V-blank counter at 0x02fffc3c, runs the
// V-blank callback slot of OSi_IrqCallbackInfo and sets the V-blank bit of the
// IRQ check flag. The SDK calls this slot's function with no argument, through
// the same cast.

void OSi_IrqVBlank(void)
{
    void (*func)(void);
    func = (void (*)(void))OSi_IrqCallbackInfo[OSi_IRQCALLBACK_NO_VBLANK].func;
    HW_VBLANK_COUNT++;
    if (func != 0)
        func();
    OS_IRQ_CHECK_FLAG |= OS_IE_V_BLANK;
}
