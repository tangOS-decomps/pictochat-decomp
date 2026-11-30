// decomp: module=unk_autoload_0 addr=0x02337958 name=SND_Init
#include "include/nitro/os/mutex.h"
#include "include/snd_command.h"

// One-shot init guarded by the flag at G_023c1930: sets the flag, hands
// G_023c1934 to OS_InitMutex, then runs SND_CommandInit and SND_AlarmInit.
//
// The two globals are adjacent but reached through SEPARATE pool words, so they
// have to be separate symbols rather than two indices into one array.

#pragma thumb on
void SND_Init(void)
{
    if (!G_023c1930) {
        G_023c1930 = TRUE;
        OS_InitMutex(&G_023c1934);
        SND_CommandInit();
        SND_AlarmInit();
    }
}
