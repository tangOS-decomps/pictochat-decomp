// decomp: module=unk_autoload_0 addr=0x02339024 name=TP_WaitBusy

// Spins until none of the given requests are still in flight (the ARM7
// clears their bits from TPi_TPCallback).

#include "include/tp.h"
#include "include/nitro/spi/tp.h"

#pragma thumb on

void TP_WaitBusy(u32 command_flgs)
{
    while (*(volatile u16 *)&G_023c3528.command_flg & command_flgs) {
    }
}
