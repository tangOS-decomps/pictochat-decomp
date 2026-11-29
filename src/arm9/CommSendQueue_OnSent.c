// decomp: module=unk_autoload_0 addr=0x0232c1e0 name=CommSendQueue_OnSent
#include "include/comm_state.h"

#pragma thumb on

/* Laid out like WMPortSendCallback; arg carries the sender's completion callback. */
typedef struct CommSendDoneArg {
    u16 command;
    u16 result;
    u8 unk_4[0x1c];
    void (*callback)(struct CommSendDoneArg *arg); /* 0x20 */
} CommSendDoneArg;

void Comm_SetState(int state);
void CommSendQueue_Pump(void);

void CommSendQueue_OnSent(CommSendDoneArg *arg)
{
    if (arg->result == 0) {
        G_023bd874 = FALSE;
        if (arg->callback != NULL) {
            arg->callback(arg);
        }
        if (!G_023bd874) {
            CommSendQueue_Pump();
        }
    } else {
        Comm_SetState(12);
    }
}
