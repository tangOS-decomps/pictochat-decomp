// decomp: module=arm7 addr=0x022c0af0 name=Main_OnResetRequest
// flags: -O4,s

// Callback NitroSpMain hands to FUN_022d7c14: asks the main loop for
// state 7, the reset path.

#pragma thumb on
#include "include/sp_main.h"
void Main_OnResetRequest(void)
{
    SP_MAIN_WORK->nextState = 7;
}
