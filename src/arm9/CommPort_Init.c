// decomp: module=unk_autoload_0 addr=0x0232b85c name=CommPort_Init
#include "include/comm_state.h"

#pragma thumb on

#define PORT_PACKET_SIZE 0xc0
#define PORT_RING_COUNT  0x40

void CommRing_Init(CommRing *ring, u32 itemSize, u16 count);
void WM_SetPortCallback(int port, void (*callback)(void), int unk);
void CommPort_OnControlRecv(void);
void CommPort_OnDataRecv(void);

void CommPort_Init(u32 size)
{
    G_023bd814.sending = 0;
    G_023bd814.unk_38 = 0;
    G_023bd814.peer = 0xffff;
    G_023bd814.unk_4 = 0;
    G_023bd814.onReceive = NULL;
    G_023bd814.unk_20 = -1;
    if (CommAlloc_023bd5fc != NULL) {
        G_023bd814.buf_30 = CommAlloc_023bd5fc(size, 0x20);
        G_023bd814.buf_34 = CommAlloc_023bd5fc(PORT_PACKET_SIZE, 0x20);
        G_023bd814.buf_c = CommAlloc_023bd5fc(PORT_PACKET_SIZE, 0x20);
        G_023bd814.buf_10 = CommAlloc_023bd5fc(PORT_PACKET_SIZE, 0x20);
    }
    G_023bd814.packetSize = PORT_PACKET_SIZE;
    CommRing_Init(&G_023bd864, 0x14, PORT_RING_COUNT);
    CommRing_Init(&G_023bd854, G_023bd814.packetSize, PORT_RING_COUNT);
    WM_SetPortCallback(13, CommPort_OnControlRecv, 0);
    WM_SetPortCallback(14, CommPort_OnDataRecv, 0);
}
