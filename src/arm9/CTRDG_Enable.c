// decomp: module=unk_autoload_0 addr=0x02332964 name=CTRDG_Enable
#include "include/ctrdg_common.h"
#include "include/os_protection_region.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/interrupt.h"
#include "include/ctrdg_pxi.h"
#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/os/protectionRegion.h"

#define HW_PR3_SLOT2 8      // protection region 3 bit: the Game Pak area
#define OS_PR3_ACCESS_MASK 0xf000
#define OS_PR3_ACCESS_RW 0x1000
#define OS_PR3_ACCESS_RO 0x5000

// Turns Game Pak access on or off. Writable access goes with the caches and
// write buffer off for that region, so writes reach the cartridge at once.
void CTRDG_Enable(BOOL enable)
{
    u32 enabled = OS_DisableInterrupts();

    G_023c130c.accessEnabled = enable;
    if (CTRDGi_IsInsertedAtBoot()) {
        OS_SetDPermissionsForProtectionRegion(OS_PR3_ACCESS_MASK, enable ? OS_PR3_ACCESS_RW : OS_PR3_ACCESS_RO);
        if (enable) {
            DC_FlushAll();
            DC_WaitWriteBufferEmpty();
            OS_DisableICacheForProtectionRegion(HW_PR3_SLOT2);
            OS_DisableDCacheForProtectionRegion(HW_PR3_SLOT2);
            OS_DisableWriteBufferForProtectionRegion(HW_PR3_SLOT2);
        } else {
            OS_EnableICacheForProtectionRegion(HW_PR3_SLOT2);
            OS_EnableDCacheForProtectionRegion(HW_PR3_SLOT2);
            OS_EnableWriteBufferForProtectionRegion(HW_PR3_SLOT2);
        }
    }
    OS_RestoreInterrupts(enabled);
}
