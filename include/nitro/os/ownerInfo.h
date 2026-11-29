#ifndef NITRO_OS_OWNERINFO_H
#define NITRO_OS_OWNERINFO_H

// NitroSDK os/ownerInfo: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OS_OWNERINFO_NICKNAME_MAX 10
#define OS_OWNERINFO_COMMENT_MAX 26

typedef struct OSOwnerInfo {
    u8 language;
    u8 favoriteColor;
    u8 birthdayMonth;
    u8 birthdayDay;
    u16 nickName[OS_OWNERINFO_NICKNAME_MAX + 1];
    u16 nickNameLength;
    u16 comment[OS_OWNERINFO_COMMENT_MAX + 1];
    u16 commentLength;
} OSOwnerInfo;

void OS_GetOwnerInfo(OSOwnerInfo *info);
void OSi_InitResourceOwners(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_OWNERINFO_H
