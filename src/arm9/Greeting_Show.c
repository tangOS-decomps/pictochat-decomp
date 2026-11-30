// decomp: module=unk_autoload_0 addr=0x023292e4 name=Greeting_Show
#include "include/clock.h"
#include "include/chat_scene.h"
#include "include/TextLayoutEngine.h"
#include "include/owner_info.h"

#pragma thumb on
#pragma optimize_for_size on

typedef struct {
    u8 month;
    u8 day;
} OwnerBirthday;

#define OWNER_BIRTHDAY ((const OwnerBirthday *)0x02fffc83)

void Greeting_Show(void)
{
    u32 *format = FUN_023260bc();
    u16 text[0x80];
    RTCDate today;

    TextLayout_DrawText(text, *format, Owner_LoadNickname());
    FUN_02326488(text, 0x10);
    Clock_GetDate(&today);
    if (today.month == OWNER_BIRTHDAY->month && today.day == OWNER_BIRTHDAY->day) {
        TextLayout_SetFont(text, Owner_LoadNickname());
        FUN_02326488(text, 0x12);
    }
}
