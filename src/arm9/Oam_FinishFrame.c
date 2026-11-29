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

    FUN_0233746c(OAM_HIDDEN_FILL, &gOamSystem.main.entries[gOamSystem.main.entryCount],
                 (OAM_ENTRY_COUNT - gOamSystem.main.entryCount) * sizeof(OamEntry));
    FUN_0233746c(OAM_HIDDEN_FILL, &gOamSystem.sub.entries[gOamSystem.sub.entryCount],
                 (OAM_ENTRY_COUNT - gOamSystem.sub.entryCount) * sizeof(OamEntry));

    for (i = 0; i < OAM_AFFINE_COUNT; i++) {
        OamBuffer_PackAffine(&gOamSystem.main.entries[i * 4], &gOamSystem.main.affine[i]);
        OamBuffer_PackAffine(&gOamSystem.sub.entries[i * 4], &gOamSystem.sub.affine[i]);
    }

    _ZN4CP1514FlushDataCacheEjj(gOamSystem.main.entries, sizeof(gOamSystem.main.entries));
    _ZN4CP1514FlushDataCacheEjj(gOamSystem.sub.entries, sizeof(gOamSystem.sub.entries));
    gOamSystem.transferPending = TRUE;
    FUN_0233210c();
}
