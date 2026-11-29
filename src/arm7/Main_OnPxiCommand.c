// decomp: module=arm7 addr=0x022c0ab0 name=Main_OnPxiCommand
// flags: -O4,s

// PXI receive callback (registered for tag 2 by NitroSpMain): turns the
// ARM9's command into the boot state the main loop should publish next.

#pragma thumb on
#include "include/sp_main.h"
void Main_OnPxiCommand(int tag, unsigned int data)
{
    if (data == 3)
        SP_MAIN_WORK->nextState = 7;
    else if (data == 7)
        SP_MAIN_WORK->nextState = 6;
    else if (data == 4)
        SP_MAIN_WORK->nextState = 10;
    else if (data == 8)
        SP_MAIN_WORK->nextState = 9;
    else if (data == 9)
        SP_MAIN_WORK->nextState = 14;
}
