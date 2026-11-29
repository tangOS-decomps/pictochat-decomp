// decomp: module=unk_autoload_0 addr=0x02332660 name=CARDi_InitRomReadFunc
#include "include/nds/types.h"

typedef int (*CARDiRomReadFunc)(void *userdata, void *buffer, u32 offset, u32 length);

typedef struct CARDiRomStatics {
    CARDiRomReadFunc readFunc;  // how card ROM reads are carried out
    u32 unk_04;
    u32 cachePage;              // ROM offset of the page held in the one-page cache
} CARDiRomStatics;

extern CARDiRomStatics G_023c10c4;

int FUN_02332598(void *userdata, void *buffer, u32 offset, u32 length);    // CPU read via the page cache

// Card ROM reads start out done by the CPU.
void CARDi_InitRomReadFunc(void)
{
    G_023c10c4.readFunc = FUN_02332598;
}
