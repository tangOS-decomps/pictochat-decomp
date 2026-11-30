// decomp: module=unk_autoload_0 addr=0x02323eb0 name=Kana_ToggleHandakuten
#include "include/kana.h"
#include "include/msl_string.h"

#pragma optimize_for_size on

static inline BOOL Kana_Contains(const u16 *string, u16 ch)
{
    return wcschr(string, ch) != NULL ? TRUE : FALSE;
}

u16 Kana_ToggleHandakuten(u16 ch)
{
    u16 base;
    u16 result;

    if (ch == KANA_NONE)
        return ch;

    if (Kana_Contains(G_0233aef4.small[1], ch)) {
        base = Kana_ToggleSmall(ch);
        result = Kana_SwapInPair(G_0233aef4.handakuten, base);
        if (result != base)
            return result;
        return ch;
    }
    return Kana_SwapInPair(G_0233aef4.handakuten, ch);
}
