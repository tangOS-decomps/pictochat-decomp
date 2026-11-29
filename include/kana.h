#ifndef KANA_H
#define KANA_H

#include "include/game_common.h"

#define KANA_NONE 0x3000 /* wide space marks "no counterpart" in the tables */

/* Two parallel character strings; the same index is the same kana in both. */
typedef const u16 *KanaPair[2];

typedef struct {
    KanaPair dakuten;
    KanaPair handakuten;
    KanaPair small;
    const u16 *plain;
    const u16 *smallForms;
    const u16 *dakutenForms;
    const u16 *handakutenForms;
} KanaTables;

extern KanaTables G_0233aef4;
extern const u16 *G_0233af0c[4];

#ifdef __cplusplus
extern "C" {
#endif
const u16 *FUN_023346a8(const u16 *string, u16 ch);

u16 Kana_ToggleSmall(u16 ch);
u16 FUN_02323e60(u16 ch);
u16 Kana_ToggleHandakuten(u16 ch);
u16 Kana_CycleVariant(u16 ch);
u16 Kana_SwapInPair(KanaPair pair, u16 ch);
#ifdef __cplusplus
}
#endif

#endif
