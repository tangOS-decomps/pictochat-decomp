#pragma thumb on
#include "include/sys_sync.h"

int Nvram_CheckUserInfoFields(const UserInfo *info)
{
    if (info->flags.languageSet && info->flags.language >= 6)
        return 0;
    if (info->flags.birthdaySet && (info->birthMonth > 12 || info->birthDay > 31))
        return 0;
    if (info->flags.nicknameSet && info->nicknameLength > 10)
        return 0;
    if (info->commentLength > 26)
        return 0;
    if (info->alarmHour > 23 || info->alarmMinute > 59)
        return 0;
    return 1;
}
