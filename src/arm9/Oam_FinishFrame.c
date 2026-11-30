// decomp: module=unk_autoload_0 addr=0x02320b9c name=Oam_FinishFrame
#pragma optimize_for_size on
#include "include/oam_buffer.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/interrupt.h"

extern void OamBuffer_PackAffine(OamEntry *dest, const OamAffine *src);

#define OAM_HIDDEN_FILL 0xC0

void Oam_FinishFrame(void)
{
    int i;

    MIi_CpuClearFast(OAM_HIDDEN_FILL, &G_0236c8a8.main.entries[G_0236c8a8.main.entryCount],
                 (OAM_ENTRY_COUNT - G_0236c8a8.main.entryCount) * sizeof(OamEntry));
    MIi_CpuClearFast(OAM_HIDDEN_FILL, &G_0236c8a8.sub.entries[G_0236c8a8.sub.entryCount],
                 (OAM_ENTRY_COUNT - G_0236c8a8.sub.entryCount) * sizeof(OamEntry));

    for (i = 0; i < OAM_AFFINE_COUNT; i++) {
        OamBuffer_PackAffine(&G_0236c8a8.main.entries[i * 4], &G_0236c8a8.main.affine[i]);
        OamBuffer_PackAffine(&G_0236c8a8.sub.entries[i * 4], &G_0236c8a8.sub.affine[i]);
    }

    DC_StoreRange(G_0236c8a8.main.entries, sizeof(G_0236c8a8.main.entries));
    DC_StoreRange(G_0236c8a8.sub.entries, sizeof(G_0236c8a8.sub.entries));
    G_0236c8a8.transferPending = TRUE;
    OS_WaitVBlankIntr();
}
