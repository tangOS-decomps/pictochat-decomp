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
    u16 makerCode;          // 0x06
    u32 gameCode;           // 0x08
} CTRDGModuleInfo;

#define CTRDG_MODULE_INFO ((CTRDGModuleInfo *)0x02fffc30)

int CTRDGi_IsInsertedAtBoot(void);
int CTRDG_IsExisting(void);

#ifdef __cplusplus
}
#endif

#endif // CTRDG_COMMON_H
