// decomp: module=unk_autoload_0 addr=0x02337d6c name=SNDi_PxiFifoCallback
// The ARM7 sends alarm notifications over the sound PXI channel.

#include "include/snd_command.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/snd/common/command.h"

#pragma thumb on

void SNDi_PxiFifoCallback(int tag, u32 data, BOOL err)
{
    u32 enabled = OS_DisableInterrupts();

    SNDi_CallAlarmHandler((int)data);
    OS_RestoreInterrupts(enabled);
}

