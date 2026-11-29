// decomp: module=unk_autoload_0 addr=0x02329d44 name=Comm_SelectChannel
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

#define CHANNEL_BITS 16

void Comm_SetState(int state);
void CommChannels_SetScanChannel(u16 channel);
void CommLink_SetChannel(u16 channel);

void Comm_SelectChannel(int room)
{
    u16 mask;
    int bit;
    int channel;

    if (Comm_GetState() != 0 && Comm_GetState() != 1) {
        return;
    }
    mask = WM_GetAllowedChannel();
    if (mask != 0) {
        bit = 0;
        G_023bd60c.room = room;
        if (room >= 3) {
            room++;
        }
        do {
            for (;;) {
                if ((1 << bit) & mask) {
                    channel = bit + 1;
                    break;
                }
                bit = (bit + 1) & (CHANNEL_BITS - 1);
            }
            bit = channel & (CHANNEL_BITS - 1);
        } while (--room >= 0);
        CommChannels_SetScanChannel(channel);
        CommLink_SetChannel(channel);
    } else {
        Comm_SetState(14);
    }
}
