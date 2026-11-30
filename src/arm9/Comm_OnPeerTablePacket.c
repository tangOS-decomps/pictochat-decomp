// decomp: module=unk_autoload_0 addr=0x0232ac90 name=Comm_OnPeerTablePacket
#include "include/comm_link.h"
#include "include/nitro/mi/memory.h"

void Comm_OnPeerTablePacket(const void *data)
{
    CommPacketHeader header;

    MI_CpuCopy8(data, &header, sizeof(header));
    CommLink_SendPeerTable();
    if (Comm_GetState() == 10) {
        Comm_SetState(7);
    }
}
