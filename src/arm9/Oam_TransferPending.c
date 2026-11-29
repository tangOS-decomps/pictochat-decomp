// decomp: module=unk_autoload_0 addr=0x02320c44 name=Oam_TransferPending
#pragma optimize_for_size on
#include "include/oam_buffer.h"

extern void FUN_023368c0(const void *src, u32 offset, u32 size);
extern void FUN_02336900(const void *src, u32 offset, u32 size);

void Oam_TransferPending(void)
{
    if (G_0236c8a8.transferPending) {
        FUN_023368c0(G_0236c8a8.main.entries, 0, sizeof(G_0236c8a8.main.entries));
        FUN_02336900(G_0236c8a8.sub.entries, 0, sizeof(G_0236c8a8.sub.entries));
    }
}
