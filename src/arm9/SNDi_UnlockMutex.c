// decomp: module=unk_autoload_0 addr=0x02337990 name=SNDi_UnlockMutex
#include "include/nitro/os/mutex.h"
#include "include/snd_command.h"

#pragma thumb on
void SNDi_UnlockMutex(void)
{
    OS_UnlockMutex(&G_023c1934);
}
