// decomp: module=unk_autoload_0 addr=0x0233083c name=OS_SetIrqStackChecker
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

// Linker-defined size of the IRQ stack; no row in symbols.txt, so it goes by
// its linked value.
extern char G_00001000[];
#define SDK_IRQ_STACKSIZE G_00001000

#define HW_DTCM_IRQ_STACK_END_OFFSET 0x3f80
#define OSi_IRQ_STACK_TOP_MAGIC 0xfddb597d
#define OSi_IRQ_STACK_BOTTOM_MAGIC 0x7bf9dd5b

// Plants the guard words the IRQ stack check looks for.
void OS_SetIrqStackChecker(void)
{
    *(u32 *)(HW_DTCM + (HW_DTCM_IRQ_STACK_END_OFFSET - sizeof(u32))) = OSi_IRQ_STACK_TOP_MAGIC;
    *(u32 *)(HW_DTCM + HW_DTCM_IRQ_STACK_END_OFFSET - (s32)SDK_IRQ_STACKSIZE) = OSi_IRQ_STACK_BOTTOM_MAGIC;
}
