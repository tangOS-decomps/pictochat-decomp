// decomp: module=unk_autoload_0 addr=0x02337990 name=SNDi_UnlockMutex
#include "include/nitro/os/mutex.h"
#include "include/nitro/snd/snd.h"

#pragma thumb on
extern int G_023c1934;
void SNDi_UnlockMutex(void) {
    OS_UnlockMutex(&G_023c1934);
}
