// decomp: module=unk_autoload_0 addr=0x023327dc name=CTRDG_IsExisting
#include "include/ctrdg_common.h"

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

typedef struct CTRDGRomCycle {
    u8 unk_00[8];
} CTRDGRomCycle;

typedef struct CTRDGLockByProc {
    u8 unk_00[8];
} CTRDGLockByProc;

typedef struct CTRDGWork {
    u8 unk_00[6];
    u16 lockID;
} CTRDGWork;

extern CTRDGWork G_023c130c;

void FUN_023328e0(u16 lockID, CTRDGLockByProc *info);   // lock the slot-2 bus
void FUN_0233291c(u16 lockID, CTRDGLockByProc *info);   // unlock it
void FUN_02332884(CTRDGRomCycle *saved);                // slowest access timing
void FUN_023328b8(CTRDGRomCycle *saved);                // restore timing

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

    FUN_023328e0(G_023c130c.lockID, &lock);
    FUN_02332884(&cycle);
    {
        u8 isRomCode = header->isRomCode;
        if ((isRomCode == CTRDG_IS_ROM_CODE && info->moduleID != header->moduleID)
            || (isRomCode != CTRDG_IS_ROM_CODE && info->moduleID != CTRDG_AGB_MODULE_ID)
            || (info->gameCode != header->gameCode && info->isAgbCartridge)) {
            info->detectPullOut = 1;
            result = 0;
        }
    }
    FUN_023328b8(&cycle);
    FUN_0233291c(G_023c130c.lockID, &lock);
    return result;
}
