#ifndef OWNER_INFO_H
#define OWNER_INFO_H

#include "include/game_common.h"
#include "include/nitro/os/ownerInfo.h"

#define OWNER_NICKNAME_MAX 10
#define OWNER_COMMENT_MAX 26

/* Owner name and message from the user settings copy in main RAM. */
typedef struct OwnerNickname {
    u16 text[OWNER_NICKNAME_MAX];
    u8 length;
} OwnerNickname;

typedef struct OwnerComment {
    u16 text[OWNER_COMMENT_MAX];
    u8 length;
} OwnerComment;

/* Copy of the NVRAM user settings the system leaves at 0x02fffc80. */
typedef struct UserInfoFlags {
    u16 language : 3;
    u16 gbaScreen : 1;
    u16 backlightLevel : 2;
    u16 autoBoot : 1;       /* start straight into the game, skipping the menu */
    u16 unk_7 : 2;
    u16 settingsLost : 1;
    u16 birthdaySet : 1;    /* bits 10, 13 and 15 gate the range checks */
    u16 unk_11 : 2;         /* on the fields they are named after */
    u16 languageSet : 1;
    u16 unk_14 : 1;
    u16 nicknameSet : 1;
} UserInfoFlags;

typedef struct UserInfo {
    u8 version;             /* 0x00 */
    u8 unk_01;
    u8 favoriteColor : 4;   /* 0x02 */
    u8 unk_02 : 4;
    u8 birthMonth;          /* 0x03 */
    u8 birthDay;            /* 0x04 */
    u8 unk_05;
    u16 nickname[10];       /* 0x06 */
    u8 nicknameLength;      /* 0x1a */
    u8 unk_1b;
    u16 comment[26];        /* 0x1c */
    u8 commentLength;       /* 0x50 */
    u8 unk_51;
    u8 alarmHour;           /* 0x52 */
    u8 alarmMinute;         /* 0x53 */
    u8 unk_54[0x10];
    UserInfoFlags flags;    /* 0x64 */
    u8 unk_66[0xa];
} UserInfo;

#define LANGUAGE_JAPANESE 0

#define OWNER_NICKNAME ((OwnerNickname *)0x02FFFC86)
#define OWNER_COMMENT ((OwnerComment *)0x02FFFC9C)
#define OWNER_BIRTHDAY ((const OSBirthday *)0x02fffc83)    /* &USER_INFO->birthMonth */
#define USER_INFO ((UserInfo *)0x02fffc80)
#define USER_INFO_FLAGS ((UserInfoFlags *)0x02fffce4)   /* &USER_INFO->flags */

u16 *Owner_LoadNickname(void);
u16 *Owner_LoadComment(void);
int Owner_GetFavoriteColor(void);

#endif
