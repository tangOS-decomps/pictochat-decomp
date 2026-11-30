#ifndef TEXT_LAYOUT_ENGINE_H
#define TEXT_LAYOUT_ENGINE_H

#include "include/game_common.h"

/* Builds string-table message id into out: the name is spliced in at the name mark
   and every digit mark becomes the glyph for digit. name may be NULL. */
void TextLayout_FormatMessage(u16 *out, int digit, const u16 *name, int id);

/* Fixed-message wrappers around TextLayout_FormatMessage (message ids 5, 6, 4, 0x34
   and 0x39). The names were coined before the callee was understood: none of them
   lays out or draws anything, each one only formats its message into out. */
void TextLayout_DrawText(u16 *out, int digit, const u16 *name);
void TextLayout_DrawGlyph(u16 *out, int digit, const u16 *name);
void TextLayout_SetFont(u16 *out, const u16 *name);
void TextLayout_SetSpacing(u16 *out, int digit);
void TextLayout_SetLineHeight(u16 *out, int digit);

#endif // TEXT_LAYOUT_ENGINE_H
