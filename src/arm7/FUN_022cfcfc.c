// decomp: module=arm7 addr=0x022cfcfc name=FUN_022cfcfc
// flags: -O4,s -noThumb
//
// The WM request pump (WMSP_RequestThread in the SDK): blocks on
// wmspW.requestQ, dispatches each request through the 0x2e-entry handler
// table at 0x023162bc, and stamps bit 15 into the api id on the way out (the
// "handled" ack the sender polls for). A NULL request means shutdown.
#include "include/wm_sp_arm7.h"

extern void (*G_023162bc[])(void *msg);

void FUN_022cfcfc(void)
{
    WMStatus *status = wmspW.status;
    WMSPWork *w = &wmspW;
    u16 *msg;
    u16 apiid;

    for (;;) {
        FUN_037c9f1c(&w->requestQ, &msg, 1);
        if (msg == NULL) {
            FUN_037c9920();
            break;
        }
        apiid = msg[0];
        if ((apiid & 0x8000) != 0) {
            apiid &= ~0x8000;
        }
        if (apiid < 0x2e) {
            status->apiBusy = TRUE;
            status->BusyApiid = apiid;
            G_023162bc[apiid](msg);
            status->apiBusy = FALSE;
        }
        msg[0] = apiid | 0x8000;
    }
}
