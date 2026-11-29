//cpp
// decomp: module=unk_autoload_0 addr=0x02330718 name=OS_InitIrqTable

#include "include/os_irq.h"

extern "C" {

typedef struct OSThreadQueue {
    void *head;
    void *tail;
} OSThreadQueue;

// Threads sleeping in OS_SleepThread until an IRQ wakes them (DTCM).
extern OSThreadQueue G_03000060;
#define OSi_IrqThreadQueue G_03000060

void OS_InitIrqTable(void)
{
    OSi_IrqThreadQueue.head = OSi_IrqThreadQueue.tail = NULL;
}

}
