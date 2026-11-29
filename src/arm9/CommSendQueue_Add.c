// decomp: module=unk_autoload_0 addr=0x0232c100 name=CommSendQueue_Add
#include "include/comm_state.h"

#pragma thumb on

/* Children are addressed three at a time (aid bits 1-3, 4-6, ... 13-15). */
#define SEND_GROUPS     5
#define SEND_GROUP_BITS 3

BOOL CommRing_Push(CommRing *ring, const void *src, u32 size);
void Comm_DropLink(void);
void Comm_SetState(int state);
void CommSendQueue_Pump(void);

BOOL CommSendQueue_Add(u16 port, void *data, u16 size, u16 aidMask, void *arg)
{
    CommSendItem item;
    int i;
    int shift;

    item.unk_8 = 0;
    item.port = port;
    item.data = data;
    item.size = size;
    item.arg = NULL;
    if (aidMask != 1) {
        for (i = 0, shift = 1; i < SEND_GROUPS; i++, shift += SEND_GROUP_BITS) {
            item.aidMask = 7 << shift;
            if (i == SEND_GROUPS - 1) {
                item.arg = arg;
            } else {
                item.arg = NULL;
            }
            if (!CommRing_Push(&G_023bd878, &item, sizeof(item))) {
                Comm_DropLink();
                Comm_SetState(12);
            }
        }
    } else {
        item.aidMask = 1;
        item.arg = arg;
        if (!CommRing_Push(&G_023bd878, &item, sizeof(item))) {
            Comm_SetState(12);
        }
    }
    if (!G_023bd874) {
        CommSendQueue_Pump();
    }
    return TRUE;
}
