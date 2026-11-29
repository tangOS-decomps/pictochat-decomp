// decomp: module=unk_autoload_0 addr=0x02337980 name=SNDi_LockMutex
#include "include/nitro/os/mutex.h"
#include "include/nitro/snd/snd.h"

#pragma thumb on
extern int G_023c1934;
void SNDi_LockMutex(void) {
    OS_LockMutex(&G_023c1934);
}
