// decomp: module=unk_autoload_0 addr=0x023321fc name=OSi_InitResourceOwners
#include "include/nds/types.h"
#include "include/nitro/os/ownerInfo.h"

#define OS_RESOURCE_COUNT 9

// Which of the nine shared resources are taken, and the owner ID of each.
typedef struct OSResourceTable {
    u32 usedMask;
    u16 owner[OS_RESOURCE_COUNT];
} OSResourceTable;

extern u32 G_023c0b14;
extern u16 G_023c0b18[OS_RESOURCE_COUNT];

void OSi_InitResourceOwners(void)
{
    int i;

    G_023c0b14 = 0;
    for (i = 0; i < OS_RESOURCE_COUNT; i++)
        G_023c0b18[i] = 0;
}
