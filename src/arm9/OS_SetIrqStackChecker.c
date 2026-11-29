// decomp: module=unk_autoload_0 addr=0x0233083c name=OS_SetIrqStackChecker
#include "include/os_irq.h"

// Linker-defined symbols: the start of DTCM and the size of the IRQ stack.
// They have no rows in symbols.txt, so they go by their linked values.
extern char G_03000000[];
extern char G_00001000[];
#define SDK_AUTOLOAD_DTCM_START G_03000000
#define SDK_IRQ_STACKSIZE G_00001000

#define HW_DTCM ((u32)SDK_AUTOLOAD_DTCM_START)
#define HW_DTCM_IRQ_STACK_END_OFFSET 0x3f80
#define OSi_IRQ_STACK_TOP_MAGIC 0xfddb597d
#define OSi_IRQ_STACK_BOTTOM_MAGIC 0x7bf9dd5b

// Plants the guard words the IRQ stack check looks for.
void OS_SetIrqStackChecker(void)
{
    *(u32 *)(HW_DTCM + (HW_DTCM_IRQ_STACK_END_OFFSET - sizeof(u32))) = OSi_IRQ_STACK_TOP_MAGIC;
    *(u32 *)(HW_DTCM + HW_DTCM_IRQ_STACK_END_OFFSET - (s32)SDK_IRQ_STACKSIZE) = OSi_IRQ_STACK_BOTTOM_MAGIC;
}
