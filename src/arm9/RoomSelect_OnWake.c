// decomp: module=unk_autoload_0 addr=0x023247b4 name=RoomSelect_OnWake
#include "include/room_select.h"

extern void Dialog_RequestClose(void);

void RoomSelect_OnWake(void)
{
    G_0239be54.state = 5;
    Dialog_RequestClose();
}
