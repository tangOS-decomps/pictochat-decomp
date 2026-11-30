// decomp: module=unk_autoload_0 addr=0x0232b8fc name=CommPort_Release
#include "include/comm_ring.h"
#include "include/comm_port.h"
#include "include/nitro/wm/wm.h"

void CommPort_Release(void)
{
    WM_SetPortCallback(COMM_PORT_CONTROL, NULL, 0);
    WM_SetPortCallback(COMM_PORT_DATA, NULL, 0);
    CommRing_Release(&G_023bd854);
    CommRing_Release(&G_023bd864);
    if (CommFree_023bd5ec != NULL) {
        CommFree_023bd5ec(G_023bd814.buf_10);
        CommFree_023bd5ec(G_023bd814.buf_c);
        CommFree_023bd5ec(G_023bd814.buf_34);
        CommFree_023bd5ec(G_023bd814.recvBuf);
    }
}
