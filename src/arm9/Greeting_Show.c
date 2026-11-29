// decomp: module=unk_autoload_0 addr=0x023292e4 name=Greeting_Show
#include "include/clock.h"

#pragma thumb on
#pragma optimize_for_size on

typedef struct {
    u8 month;
    u8 day;
} OwnerBirthday;

#define OWNER_BIRTHDAY ((const OwnerBirthday *)0x02fffc83)

extern void *FUN_023260bc(void);
extern u16 *Owner_LoadNickname(void);
extern int TextLayout_DrawText(u16 *out, u32 format, const u16 *name);
extern int TextLayout_SetFont(u16 *out, const u16 *name);
extern void FUN_02326488(const u16 *text, int unk);

void Greeting_Show(void)
{
    u32 *format = (u32 *)FUN_023260bc();
    u16 text[0x80];
    ClockDate today;

    TextLayout_DrawText(text, *format, Owner_LoadNickname());
    FUN_02326488(text, 0x10);
    Clock_GetDate(&today);
    if (today.month == OWNER_BIRTHDAY->month && today.day == OWNER_BIRTHDAY->day) {
        TextLayout_SetFont(text, Owner_LoadNickname());
        FUN_02326488(text, 0x12);
    }
}
