// decomp: module=unk_autoload_0 addr=0x0233219c name=OS_GetOwnerInfo
#include "include/nds/types.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/ownerInfo.h"
#include "include/owner_info.h"

void OS_GetOwnerInfo(OSOwnerInfo *info)
{
    UserInfo *src = USER_INFO;

    info->language = src->flags.language;
    info->favoriteColor = src->favoriteColor;
    info->birthdayMonth = src->birthMonth;
    info->birthdayDay = src->birthDay;
    info->nickNameLength = src->nicknameLength;
    info->commentLength = src->commentLength;
    MIi_CpuCopy16(src->nickname, info->nickName, OS_OWNERINFO_NICKNAME_MAX * sizeof(u16));
    MIi_CpuCopy16(src->comment, info->comment, OS_OWNERINFO_COMMENT_MAX * sizeof(u16));
    info->nickName[OS_OWNERINFO_NICKNAME_MAX] = 0;
    info->comment[OS_OWNERINFO_COMMENT_MAX] = 0;
}
