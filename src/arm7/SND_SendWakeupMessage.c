// decomp: module=arm7 addr=0x022c7bb0 name=SND_SendWakeupMessage
// flags: -O4,s
#include "include/snd_main_arm7.h"
#include "include/os_wram_arm7.h"

#pragma thumb on

void SND_SendWakeupMessage(void)
{
    (void)FUN_037fd140(&SNDi_MesgQueue, (OSMessage)SND_MESSAGE_WAKEUP_THREAD, 0);
}
