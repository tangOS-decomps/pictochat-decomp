// decomp: module=unk_autoload_0 addr=0x02339ebc name=RtcGetDayOfWeek
// Day of the week for a date (0 = Sunday), by Zeller's congruence with
// January and February counted as months 11 and 12 of the previous year.

#include "include/rtc.h"

#pragma thumb on

s32 RtcGetDayOfWeek(const RTCDate *date)
{
    s32 year = date->year + 2000;
    s32 month = date->month - 2;
    s32 day = date->day;
    s32 century;

    if (month < 1) {
        month += 12;
        year--;
    }
    century = year / 100;
    year = year % 100;

    return ((26 * month - 2) / 10 + day + year + year / 4 + century / 4 + 5 * century) % 7;
}
