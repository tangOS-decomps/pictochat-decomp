// decomp: module=unk_autoload_0 addr=0x0233621c name=Mem_ZeroBytes
#include "include/game_common.h"

#pragma thumb on
void *Mem_ZeroBytes(void *p, int n)
{
    u8 *q = p;

    if (p == NULL) return p;
    if (n == 0) return p;
    do {
        n--;
        *q++ = 0;
    } while (n != 0);
    return p;
}
