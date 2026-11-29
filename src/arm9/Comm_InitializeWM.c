// decomp: module=unk_autoload_0 addr=0x02329a5c name=Comm_InitializeWM
#include "include/nitro/wm/wm.h"

extern void Comm_SetState(int);
extern void Comm_OnInitialized(void);

typedef struct {
    unsigned short version;
    unsigned short reserved;
    void *data;
} G_023BD5E0;

int Comm_InitializeWM(void)
{
    void (*cb)(void) = Comm_OnInitialized;
    G_023BD5E0 *g = (G_023BD5E0 *)0x023BD5E0;
    int result;

    do {
        result = WM_Initialize(g->data, cb, g->version);
    } while (result == 4);

    if (result != 2) {
        Comm_SetState(0);
        return 0;
    }
    return 1;
}
