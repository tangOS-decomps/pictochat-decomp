// decomp: module=unk_autoload_0 addr=0x02321d20 name=StringTable_GetStringForLanguage
#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/string_table.h"

typedef struct {
    const u32 *info;    /* INF1 entries: offset of each string in data */
    const u8 *data;     /* DAT1 payload, UTF-8 */
} StringTableFile;

extern StringTableFile G_0238dbf8[];
extern u16 G_0238dc28[];

const u16 *StringTable_GetStringForLanguage(int id, int language)
{
    const u8 *src = G_0238dbf8[language].data + G_0238dbf8[language].info[(u16)id];
    u16 *dest = G_0238dc28;
    u8 c;

    while (*src != 0) {
        c = *src;
        if (c < 0x80) {
            *dest = c;
            src++;
        } else if (c >= 0xe0) {
            *dest = (((c & 0xf) << 4 | (src[1] >> 2 & 0xf)) << 8) | ((src[1] & 3) << 6 | (src[2] & 0x3f));
            src += 3;
        } else if ((c & 0xe0) == 0xc0) {
            *dest = (u16)((c & 3) << 6) | (u16)(src[1] & 0x3f) | ((u16)((c & 0x1c) >> 2) << 8);
            src += 2;
        }
        dest++;
    }
    *dest = 0;
    return G_0238dc28;
}
