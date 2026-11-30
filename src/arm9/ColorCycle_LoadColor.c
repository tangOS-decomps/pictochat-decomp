// decomp: module=unk_autoload_0 addr=0x02328e04 name=ColorCycle_LoadColor
#include "include/screen_fade.h"
#pragma thumb on
extern void FUN_02336881(unsigned short *, int, int);
extern unsigned short G_023486E4[];
void ColorCycle_LoadColor(int a) {
    FUN_02336881(&G_023486E4[a], 0xB8, 2);
}
