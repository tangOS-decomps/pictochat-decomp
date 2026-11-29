// decomp: module=unk_autoload_0 addr=0x0232ad44 name=Comm_OnHostPeerTable
#include "include/comm_state.h"

#pragma thumb on

void MI_CpuCopy8(const void *src, void *dest, u32 size);
void CommLink_DumpPeerTable(void);
void Comm_SetState(int state);

void Comm_OnHostPeerTable(const u8 *data)
{
    CommPacketHeader header;

    MI_CpuCopy8(data, &header, sizeof(header));
    MI_CpuCopy8(data + sizeof(header), G_023bd7b4, sizeof(G_023bd7b4));
    CommLink_DumpPeerTable();
    if (Comm_GetState() == 8 || Comm_GetState() == 9) {
        Comm_SetState(6);
    }
}
