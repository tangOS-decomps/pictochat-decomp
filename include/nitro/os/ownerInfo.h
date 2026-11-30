#ifndef NITRO_OS_OWNERINFO_H
#define NITRO_OS_OWNERINFO_H

// NitroSDK os_ownerInfo: the user settings (name, birthday, language,
// colour) the firmware leaves in main RAM.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OS_OWNERINFO_NICKNAME_MAX 10
#define OS_OWNERINFO_COMMENT_MAX 26

typedef struct OSBirthday {
    u8 month;
    u8 day;
} OSBirthday;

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
