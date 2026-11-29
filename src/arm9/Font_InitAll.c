// decomp: module=unk_autoload_0 addr=0x02321be0 name=Font_InitAll
#pragma optimize_for_size on
#include "include/message_table.h"

#define FONT_COUNT 4

extern Font G_0238db74[FONT_COUNT];
extern const u8 G_0233c568[];
extern const u8 G_0233bbd4[];
extern const u8 G_0233ea04[];
extern const u8 G_0233bdbc[];
extern const u8 G_0233c458[];
extern const u8 G_0233bb88[];
extern const u8 G_0233bec4[];
extern const u8 G_0233bb14[];
extern u16 G_0233ad28;

extern void FUN_0232daa8(Font *font, const void *glyphs, const void *widths);
extern void Font_SetDefaultChar(Font *font, u16 value);

void Font_InitAll(void)
{
    int i;

    FUN_0232daa8(&G_0238db74[0], G_0233c568, G_0233bbd4);
    FUN_0232daa8(&G_0238db74[1], G_0233ea04, G_0233bdbc);
    FUN_0232daa8(&G_0238db74[2], G_0233c458, G_0233bb88);
    FUN_0232daa8(&G_0238db74[3], G_0233bec4, G_0233bb14);
    for (i = 0; i < sizeof(G_0238db74) / sizeof(G_0238db74[0]); i++) {
        Font_SetDefaultChar(&G_0238db74[i], G_0233ad28);
    }
}
