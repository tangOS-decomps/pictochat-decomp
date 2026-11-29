// decomp: module=unk_autoload_0 addr=0x02320c44 name=Oam_TransferPending
#pragma optimize_for_size on
#include "include/oam_buffer.h"

extern void FUN_023368c0(const void *src, u32 offset, u32 size);
extern void FUN_02336900(const void *src, u32 offset, u32 size);

void Oam_TransferPending(void)
{
    if (gOamSystem.transferPending) {
        FUN_023368c0(gOamSystem.main.entries, 0, sizeof(gOamSystem.main.entries));
        FUN_02336900(gOamSystem.sub.entries, 0, sizeof(gOamSystem.sub.entries));
    }
}
