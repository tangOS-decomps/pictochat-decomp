// decomp: module=unk_autoload_0 addr=0x0232a824 name=CommLink_SendPeerTable
#include "include/comm_state.h"
#include "include/nitro/mi/memory.h"

#pragma thumb on

#define RAND_MULTIPLIER 0x5eedf715
#define RAND_INCREMENT  0x1b0cb173

void CommSendQueue_Add(int unk, void *data, u32 size, u16 aidMask, void (*callback)(void *arg));
void CommLink_OnPeerTableSent(void *arg);

void CommLink_SendPeerTable(void)
{
    CommPacketHeader header;

    if (G_023bd698.peerTableBusy == 0) {
        G_023bd698.peerTableBusy = 1;
        G_023bd698.peerTablePending = 0;
        header.kind = 4;
        header.size = sizeof(header) + sizeof(G_023bd7b4);
        header.seed = G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
        MI_CpuCopy8(&header, G_023bd698.buf_44, sizeof(header));
        MI_CpuCopy8(G_023bd7b4, (u8 *)G_023bd698.buf_44 + sizeof(header), sizeof(G_023bd7b4));
        CommSendQueue_Add(12, G_023bd698.buf_44, sizeof(header) + sizeof(G_023bd7b4), 0xffff, CommLink_OnPeerTableSent);
    } else {
        G_023bd698.peerTablePending = 1;
    }
}
