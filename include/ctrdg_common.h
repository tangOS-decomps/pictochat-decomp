#ifndef CTRDG_COMMON_H
#define CTRDG_COMMON_H

// Game Pak (slot-2 cartridge) state shared by the CTRDG functions.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

// What the launcher found in slot 2 at boot (HW_CTRDG_MODULE_INFO_BUF).
typedef struct CTRDGModuleInfo {
    u16 moduleID;           // 0xffff when nothing was inserted
    u8 exLsiID[3];
    u8 isAgbCartridge : 1;  // 0x05
    u8 detectPullOut : 1;
    u8 rsv : 6;
    u8 rsv2;
    u8 unk_07;
    u16 makerCode;
    u32 gameCode;
} CTRDGModuleInfo;

#define CTRDG_MODULE_INFO ((CTRDGModuleInfo *)0x02fffc30)

int CTRDGi_IsInsertedAtBoot(void);
int FUN_023327dc(void);     // CTRDG_IsExisting, rechecks the slot

#ifdef __cplusplus
}
#endif

#endif // CTRDG_COMMON_H
