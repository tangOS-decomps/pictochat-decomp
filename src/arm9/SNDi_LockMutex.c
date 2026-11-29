// decomp: module=unk_autoload_0 addr=0x02337980 name=SNDi_LockMutex
#include "include/nitro/os/mutex.h"
#include "include/snd_command.h"

#pragma thumb on
void SNDi_LockMutex(void)
{
    OS_LockMutex(&G_023c1934);
}
