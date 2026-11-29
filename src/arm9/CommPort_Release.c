// decomp: module=unk_autoload_0 addr=0x0232b8fc name=CommPort_Release
#include "include/comm_state.h"

#pragma thumb on

void WM_SetPortCallback(int port, void (*callback)(void), int unk);
void CommRing_Release(CommRing *ring);

void CommPort_Release(void)
{
    WM_SetPortCallback(13, NULL, 0);
    WM_SetPortCallback(14, NULL, 0);
    CommRing_Release(&G_023bd854);
    CommRing_Release(&G_023bd864);
    if (CommFree_023bd5ec != NULL) {
        CommFree_023bd5ec(G_023bd814.buf_10);
        CommFree_023bd5ec(G_023bd814.buf_c);
        CommFree_023bd5ec(G_023bd814.buf_34);
        CommFree_023bd5ec(G_023bd814.buf_30);
    }
}
