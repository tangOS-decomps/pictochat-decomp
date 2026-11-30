#pragma optimize_for_size on
#include "include/oam_buffer.h"
#include "include/nitro/gx/gx_load.h"

void Oam_TransferPending(void)
{
    if (G_0236c8a8.transferPending) {
        GX_LoadOAM(G_0236c8a8.main.entries, 0, sizeof(G_0236c8a8.main.entries));
        GXS_LoadOAM(G_0236c8a8.sub.entries, 0, sizeof(G_0236c8a8.sub.entries));
    }
}
