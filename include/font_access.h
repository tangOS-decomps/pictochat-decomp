#ifndef FONT_ACCESS_H
#define FONT_ACCESS_H

#include "include/message_table.h"

/* Accessors for the font table G_0238db74 (see Font_InitAll). */
Font *Font_GetCanvasFont(void);   /* fonts[0], the one the draw canvas types with */
Font *Font_GetSecondFont(void);   /* fonts[1] */

#endif
