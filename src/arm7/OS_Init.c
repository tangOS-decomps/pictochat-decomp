// decomp: module=arm7 addr=0x022c59c8 name=OS_Init
// flags: -O4,s -noThumb
// ARM7 subsystem bring-up: calls each init entry point in a fixed order and
// finishes with the "init complete" notifier.  FUN_022c59fc and FUN_022c5a08
// are the ARM->Thumb veneers the linker parked immediately after this
// function; their real targets are the Thumb entries 0x037fed78 and
// 0x03803f50 (see lever 5 - the reloc resolves to the veneer, not the entry).
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/arena.h"
#include "include/nitro/os/exception.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/spinlock.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/thread.h"
#include "include/nitro/os/tick.h"

extern void FUN_022c59fc(void);
extern void FUN_022c5a08(void);

void OS_Init(void) {
    FUN_022c59fc();
    OS_InitArena();
    OS_InitLock();
    OS_InitIrqTable();
    OS_InitException();
    OS_InitTick();
    OS_InitAlarm();
    OS_InitThread();
    OS_InitReset();
    FUN_022c5a08();
}
