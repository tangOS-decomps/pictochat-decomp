#ifndef STRING_TABLE_H
#define STRING_TABLE_H

#include "include/nds/types.h"

/* The game's UI strings, one table per language. */

extern int G_0238dbf4;      /* the language StringTable_GetString reads */

const u16 *StringTable_GetString(int id);
const u16 *StringTable_GetStringForLanguage(int id, int language);
int StringTable_GetMessageId(int stringId);
void StringTable_SetLanguage(int language);

#endif
