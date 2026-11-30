// decomp: module=arm7 addr=0x022c7bcc name=SNDi_AlarmCallback
// flags: -O4,s
#include "include/snd_main_arm7.h"
#include "include/os_wram_arm7.h"

// Interval alarm handler: posts the periodic message to the sound thread.

#pragma thumb on

void SNDi_AlarmCallback(void *arg)
{
    (void)FUN_037fd140(&SNDi_MesgQueue, (OSMessage)SND_MESSAGE_PERIODIC, 0);
}
