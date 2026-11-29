// decomp: module=unk_autoload_0 addr=0x0233219c name=OS_GetOwnerInfo
#include "include/nds/types.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/ownerInfo.h"



// User settings as the firmware leaves them in main RAM.
typedef struct OSNitroUserInfo {
    u8 version;
    u8 unk_01;
    u8 favoriteColor : 4;
    u8 unk_02 : 4;
    u8 birthdayMonth;
    u8 birthdayDay;
    u8 unk_05;
    u16 nickName[OS_OWNERINFO_NICKNAME_MAX];
    u8 nickNameLength;
    u8 unk_1b;
    u16 comment[OS_OWNERINFO_COMMENT_MAX];
    u8 commentLength;
    u8 unk_51[0x13];
    u16 language : 3;
    u16 unk_64 : 13;
} OSNitroUserInfo;

#define OS_NITRO_USER_INFO ((OSNitroUserInfo *)0x02fffc80)

void OS_GetOwnerInfo(OSOwnerInfo *info)
{
    OSNitroUserInfo *src = OS_NITRO_USER_INFO;

    info->language = src->language;
    info->favoriteColor = src->favoriteColor;
    info->birthdayMonth = src->birthdayMonth;
    info->birthdayDay = src->birthdayDay;
    info->nickNameLength = src->nickNameLength;
    info->commentLength = src->commentLength;
    MIi_CpuCopy16(src->nickName, info->nickName, OS_OWNERINFO_NICKNAME_MAX * sizeof(u16));
    MIi_CpuCopy16(src->comment, info->comment, OS_OWNERINFO_COMMENT_MAX * sizeof(u16));
    info->nickName[OS_OWNERINFO_NICKNAME_MAX] = 0;
    info->comment[OS_OWNERINFO_COMMENT_MAX] = 0;
}
