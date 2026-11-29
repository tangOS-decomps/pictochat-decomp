//cpp
// decomp: module=unk_autoload_0 addr=0x0232d4cc name=Card_SendChipIdCommand
#pragma thumb on
#include "include/sys_sync.h"

extern "C" void Card_SendChipIdCommand(void)
{
    u32 command[2];

    command[0] = 0;
    command[1] = 0xb8000000;    // read chip ID
    Card_SetCommand(command);
    REG_CARD_CTRL = cardCheck.romCtrl | 0xa7000000;
}
