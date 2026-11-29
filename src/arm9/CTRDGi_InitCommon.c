// decomp: module=unk_autoload_0 addr=0x02332788 name=CTRDGi_InitCommon
#include "include/nds/types.h"

#define SVC_CPUSET_FILL32(words) (0x05000000 | (words))

typedef struct CTRDGWork {
    u8 unk_00[6];
    u16 lockID;             // 0x06
} CTRDGWork;

extern CTRDGWork G_023c130c;
extern u32 G_023c1310;

void SVC_CpuSet(const void *src, void *dst, u32 control);
s32 OS_GetLockID(void);

// Clears the CTRDG work area and takes a lock ID for the Game Pak bus.
void CTRDGi_InitCommon(void)
{
    u32 zero = 0;

    SVC_CpuSet(&zero, &G_023c1310, SVC_CPUSET_FILL32(1));
    G_023c130c.lockID = (u16)OS_GetLockID();
}
