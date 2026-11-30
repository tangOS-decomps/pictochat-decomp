// decomp: module=unk_autoload_0 addr=0x023243a0 name=Kana_SwapInPair
#include "include/kana.h"
#include "include/msl_string.h"

#pragma optimize_for_size on

u16 Kana_SwapInPair(KanaPair pair, u16 ch)
{
    int i;

    for (i = 0; i < 2; i++) {
        const u16 *found = wcschr(pair[i], ch);

        if (found != NULL) {
            u16 other = pair[1 - i][found - pair[i]];

            if (other != KANA_NONE)
                return other;
            return ch;
        }
    }
    return ch;
}
