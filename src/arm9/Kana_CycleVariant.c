// decomp: module=unk_autoload_0 addr=0x02323f00 name=Kana_CycleVariant
#include "include/kana.h"
#include "include/msl_string.h"

#pragma optimize_for_size on

#define KANA_VARIANT_TABLES 4

u16 Kana_CycleVariant(u16 ch)
{
    int table;
    int index;
    int step;

    if (ch == KANA_NONE)
        return ch;

    for (table = 0; table < KANA_VARIANT_TABLES; table++) {
        const u16 *found = wcschr(G_0233af0c[table], ch);

        if (found != NULL) {
            index = found - G_0233af0c[table];
            break;
        }
    }
    if (table < KANA_VARIANT_TABLES) {
        for (step = 1; step < KANA_VARIANT_TABLES; step++) {
            const u16 *variants = G_0233af0c[(table + step) % KANA_VARIANT_TABLES];

            if (variants[index] != KANA_NONE)
                return variants[index];
        }
    } else {
        return ch;
    }
    return ch;
}
