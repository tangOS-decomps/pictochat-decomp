// flags: -O4,p
#include "include/game_common.h"

#pragma push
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
#pragma pop
