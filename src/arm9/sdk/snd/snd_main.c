// flags: -O4,p
#include "include/nitro/os/mutex.h"
#include "include/snd_command.h"

#pragma push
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
#pragma pop

#pragma push
#pragma thumb on
void SNDi_LockMutex(void)
{
    OS_LockMutex(&G_023c1934);
}
#pragma pop

#pragma push
#pragma thumb on
void SNDi_UnlockMutex(void)
{
    OS_UnlockMutex(&G_023c1934);
}
#pragma pop
