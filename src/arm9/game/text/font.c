// flags: -O4,p
#include "include/font_access.h"

#pragma push
#pragma optimize_for_size on

/* Glyph block and character map of each font. */
extern const FontGlyphHeader G_0233c568;
extern const FontMapHeader G_0233bbd4;
extern const FontGlyphHeader G_0233ea04;
extern const FontMapHeader G_0233bdbc;
extern const FontGlyphHeader G_0233c458;
extern const FontMapHeader G_0233bb88;
extern const FontGlyphHeader G_0233bec4;
extern const FontMapHeader G_0233bb14;
extern u16 G_0233ad28;      /* code drawn for characters a font lacks */

void Font_InitAll(void)
{
    int i;

    Font_Init(&G_0238db74[0], &G_0233c568, &G_0233bbd4);
    Font_Init(&G_0238db74[1], &G_0233ea04, &G_0233bdbc);
    Font_Init(&G_0238db74[2], &G_0233c458, &G_0233bb88);
    Font_Init(&G_0238db74[3], &G_0233bec4, &G_0233bb14);
    for (i = 0; i < sizeof(G_0238db74) / sizeof(G_0238db74[0]); i++) {
        Font_SetDefaultChar(&G_0238db74[i], G_0233ad28);
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

Font *Font_GetTable(void)
{
    return G_0238db74;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

Font *Font_GetCanvasFont(void)
{
    return &G_0238db74[0];
}
#pragma pop

#pragma push
#pragma optimize_for_size on

Font *Font_GetSecondFont(void)
{
    return &G_0238db74[1];
}
#pragma pop
