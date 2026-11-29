// decomp: module=unk_autoload_0 addr=0x0232981c name=Comm_HandleRequest
#include "include/comm_state.h"

#pragma thumb on
#pragma optimize_for_size on

void Comm_RequestReset(void);
void Comm_RequestEnd(void);
void Comm_RequestStop(void);

/* Carries out a pending request; TRUE when something was busy or done. */
BOOL Comm_HandleRequest(void)
{
    BOOL handled = FALSE;

    if (G_023bd5e0.unk_10 != 0) {
        handled = TRUE;
    } else {
        switch (G_023bd5e0.request) {
        case 1:
            Comm_RequestReset();
            handled = TRUE;
            break;
        case 2:
            Comm_RequestEnd();
            handled = TRUE;
            break;
        case 3:
            Comm_RequestStop();
            handled = TRUE;
            break;
        }
    }
    return handled;
}
