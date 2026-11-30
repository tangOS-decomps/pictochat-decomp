// decomp: module=unk_autoload_0 addr=0x023292a8 name=Comm_GetPeer
#include "include/comm_queue.h"

CommPeer *Comm_GetPeer(int index)
{
    return &G_023a0f70[index];
}
