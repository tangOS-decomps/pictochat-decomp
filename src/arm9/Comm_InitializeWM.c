// decomp: module=unk_autoload_0 addr=0x02329a5c name=Comm_InitializeWM
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

extern void Comm_SetState(int);

int Comm_InitializeWM(void)
{
    WMCallbackFunc cb = Comm_OnInitialized;
    int result;

    do {
        result = WM_Initialize(G_023bd5e0.work, cb, G_023bd5e0.dmaNo);
    } while (result == WM_ERRCODE_WM_DISABLE);

    if (result != WM_ERRCODE_OPERATING) {
        Comm_SetState(0);
        return 0;
    }
    return 1;
}
