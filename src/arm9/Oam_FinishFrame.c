// decomp: module=unk_autoload_0 addr=0x02320b9c name=Oam_FinishFrame
#pragma optimize_for_size on
#include "include/oam_buffer.h"

extern void FUN_0233746c(u32 value, void *dest, u32 size);
extern void OamBuffer_PackAffine(OamEntry *dest, const OamAffine *src);
extern void _ZN4CP1514FlushDataCacheEjj(const void *addr, u32 size);
extern void FUN_0233210c(void);

#define OAM_HIDDEN_FILL 0xC0

void Oam_FinishFrame(void)
{
    int i;

    FUN_0233746c(OAM_HIDDEN_FILL, &G_0236c8a8.main.entries[G_0236c8a8.main.entryCount],
                 (OAM_ENTRY_COUNT - G_0236c8a8.main.entryCount) * sizeof(OamEntry));
    FUN_0233746c(OAM_HIDDEN_FILL, &G_0236c8a8.sub.entries[G_0236c8a8.sub.entryCount],
                 (OAM_ENTRY_COUNT - G_0236c8a8.sub.entryCount) * sizeof(OamEntry));

    for (i = 0; i < OAM_AFFINE_COUNT; i++) {
        OamBuffer_PackAffine(&G_0236c8a8.main.entries[i * 4], &G_0236c8a8.main.affine[i]);
        OamBuffer_PackAffine(&G_0236c8a8.sub.entries[i * 4], &G_0236c8a8.sub.affine[i]);
    }

    _ZN4CP1514FlushDataCacheEjj(G_0236c8a8.main.entries, sizeof(G_0236c8a8.main.entries));
    _ZN4CP1514FlushDataCacheEjj(G_0236c8a8.sub.entries, sizeof(G_0236c8a8.sub.entries));
    G_0236c8a8.transferPending = TRUE;
    FUN_0233210c();
}
