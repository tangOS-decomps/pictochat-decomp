//cpp
// decomp: module=unk_autoload_0 addr=0x02329978 name=Comm_GetStatusBuffer
#include "include/comm_state.h"

#pragma thumb on
#pragma optimize_for_size on

namespace CP15 { void InvalidateDataCache(u32 start, u32 size); }

#define COMM_STATUS_SIZE 0x7d0

typedef struct {
    u32 unk_0;
    void *status;
} CommWork;

extern "C" void *Comm_GetStatusBuffer(void)
{
    CP15::InvalidateDataCache((u32)((CommWork *)G_023bd5e0.unk_4)->status, COMM_STATUS_SIZE);
    return ((CommWork *)G_023bd5e0.unk_4)->status;
}
