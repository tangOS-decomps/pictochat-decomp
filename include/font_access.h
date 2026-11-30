#ifndef FONT_ACCESS_H
#define FONT_ACCESS_H

#include "include/font.h"

#define FONT_COUNT 4

/* The game's fonts, set up by Font_InitAll. */
extern Font G_0238db74[FONT_COUNT];

void Font_InitAll(void);
Font *Font_GetTable(void);
Font *Font_GetCanvasFont(void);   /* fonts[0], the one the draw canvas types with */
Font *Font_GetSecondFont(void);   /* fonts[1] */

#endif
