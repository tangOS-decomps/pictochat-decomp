// decomp: module=unk_autoload_0 addr=0x02329978 name=Comm_GetStatusBuffer
#include "include/comm_state.h"
#include "include/nitro/os/cache.h"

#pragma thumb on
#pragma optimize_for_size on

#define COMM_STATUS_SIZE 0x7d0

typedef struct {
    u32 unk_0;
    void *status;
} CommWork;

void *Comm_GetStatusBuffer(void)
{
    DC_InvalidateRange(((CommWork *)G_023bd5e0.unk_4)->status, COMM_STATUS_SIZE);
    return ((CommWork *)G_023bd5e0.unk_4)->status;
}
