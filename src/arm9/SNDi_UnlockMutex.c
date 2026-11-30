#include "include/nitro/os/mutex.h"
#include "include/snd_command.h"

#pragma thumb on
void SNDi_UnlockMutex(void)
{
    OS_UnlockMutex(&G_023c1934);
}
