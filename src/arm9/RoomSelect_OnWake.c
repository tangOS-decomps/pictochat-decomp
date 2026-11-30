#include "include/room_select.h"
#include "include/dialog.h"

void RoomSelect_OnWake(void)
{
    G_0239be54.state = 5;
    Dialog_RequestClose();
}
