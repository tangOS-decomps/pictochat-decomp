// flags: -O4,p
#include "include/comm_ring.h"
#include "include/comm_send_queue.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/wm/wm.h"

#define SEND_QUEUE_COUNT 0x40

void CommSendQueue_Init(void)
{
    G_023bd874 = FALSE;
    CommRing_Init(&G_023bd878, sizeof(CommSendItem), SEND_QUEUE_COUNT);
}

void CommSendQueue_Release(void)
{
    CommRing_Release(&G_023bd878);
}

void CommSendQueue_Clear(void)
{
    G_023bd874 = FALSE;
    CommRing_Clear(&G_023bd878);
}

/* TRUE when nothing is queued and no send is in flight. */
BOOL CommSendQueue_IsIdle(void)
{
    if (CommRing_IsEmpty(&G_023bd878) && !G_023bd874) {
        return TRUE;
    }
    return FALSE;
}

/* Children are addressed three at a time (aid bits 1-3, 4-6, ... 13-15). */
#define SEND_GROUPS     5
#define SEND_GROUP_BITS 3

BOOL CommSendQueue_Add(u16 port, void *data, u16 size, u16 aidMask, WMCallbackFunc callback)
{
    CommSendItem item;
    int i;
    int shift;

    item.unk_8 = 0;
    item.port = port;
    item.data = data;
    item.size = size;
    item.callback = NULL;
    if (aidMask != 1) {
        for (i = 0, shift = 1; i < SEND_GROUPS; i++, shift += SEND_GROUP_BITS) {
            item.aidMask = 7 << shift;
            if (i == SEND_GROUPS - 1) {
                item.callback = callback;
            } else {
                item.callback = NULL;
            }
            if (!CommRing_Push(&G_023bd878, &item, sizeof(item))) {
                Comm_DropLink();
                Comm_SetState(COMM_STATE_FAILED);
            }
        }
    } else {
        item.aidMask = 1;
        item.callback = callback;
        if (!CommRing_Push(&G_023bd878, &item, sizeof(item))) {
            Comm_SetState(COMM_STATE_FAILED);
        }
    }
    if (!G_023bd874) {
        CommSendQueue_Pump();
    }
    return TRUE;
}

#define SEND_PRIORITY 2

void CommSendQueue_Pump(void)
{
    CommSendItem item;
    int result;

    if (CommRing_IsEmpty(&G_023bd878)) {
        return;
    }
    MI_CpuFill8(&item, 0, sizeof(item));
    CommRing_Pop(&G_023bd878, &item, sizeof(item));
    /* The completion callback rides along as the send's arg. */
    result = WM_SetMPDataToPortEx(CommSendQueue_OnSent, (void *)item.callback, item.data, item.size, item.aidMask, item.port, SEND_PRIORITY);
    if (result == 2 || result == 7) {
        G_023bd874 = TRUE;
    }
}

/* WM_SetMPDataToPortEx completion for the send CommSendQueue_Pump started.
   The send's arg is the completion callback the sender queued. */
void CommSendQueue_OnSent(void *arg)
{
    WMPortSendCallback *cb = arg;

    if (cb->errcode == WM_ERRCODE_SUCCESS) {
        G_023bd874 = FALSE;
        if (cb->arg != NULL) {
            ((WMCallbackFunc)cb->arg)(cb);
        }
        if (!G_023bd874) {
            CommSendQueue_Pump();
        }
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}
