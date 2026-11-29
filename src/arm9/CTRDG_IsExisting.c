// decomp: module=unk_autoload_0 addr=0x023327dc name=CTRDG_IsExisting
#include "include/ctrdg_common.h"
#include "include/nitro/ctrdg/ctrdg.h"

#define CTRDG_IS_ROM_CODE 0x96

// Header of whatever is in slot 2 right now, read over the Game Pak bus.
typedef struct CTRDGHeader {
    u8 unk_00[0xac];
    u32 gameCode;           // 0xac
    u16 makerCode;          // 0xb0
    u8 isRomCode;           // 0xb2
    u8 unk_b3[0xb];
    u16 moduleID;           // 0xbe
} CTRDGHeader;

#define CTRDG_HEADER ((CTRDGHeader *)0x08000000)
#define CTRDG_AGB_MODULE_ID (*(u16 *)0x0801fffe)

// Checks the Game Pak seen at boot is still in the slot; latches the pulled-out bit if not.
int CTRDG_IsExisting(void)
{
    int result = 1;
    CTRDGLockByProc lock;
    CTRDGRomCycle cycle;
    CTRDGHeader *header = CTRDG_HEADER;
    CTRDGModuleInfo *info;

    if (!CTRDGi_IsInsertedAtBoot())
        return 0;
    info = CTRDG_MODULE_INFO;
    if (info->detectPullOut == 1)
        return 0;

    CTRDGi_LockByProcessor(G_023c130c.lockID, &lock);
    CTRDGi_ChangeLatestAccessCycle(&cycle);
    {
        u8 isRomCode = header->isRomCode;
        if ((isRomCode == CTRDG_IS_ROM_CODE && info->moduleID != header->moduleID)
            || (isRomCode != CTRDG_IS_ROM_CODE && info->moduleID != CTRDG_AGB_MODULE_ID)
            || (info->gameCode != header->gameCode && info->isAgbCartridge)) {
            info->detectPullOut = 1;
            result = 0;
        }
    }
    CTRDGi_RestoreAccessCycle(&cycle);
    CTRDGi_UnlockByProcessor(G_023c130c.lockID, &lock);
    return result;
}
