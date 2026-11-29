// decomp: module=unk_autoload_0 addr=0x023373c4 name=MIi_CheckDma0SourceAddress
#pragma thumb on
#include "include/nds/types.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/os/system.h"

void MIi_CheckDma0SourceAddress(u32 dmaNo, u32 src, u32 size, u32 dir)
{
    if (dmaNo == 0) {
        u32 start = src & 0xff000000;
        u32 end;

        switch (dir) {
        case 0:
            src += size;
            break;
        case 0x00800000:
            src -= size;
            break;
        }
        end = src & 0xff000000;
        if (start == 0x04000000 || start >= 0x08000000 || end == 0x04000000 || end >= 0x08000000) {
            OSi_TerminateAfterExitHook();
        }
    }
}
