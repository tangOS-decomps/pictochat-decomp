// decomp: module=unk_autoload_0 addr=0x023345d0 name=FUN_023345d0
// verify: python tools/match.py --c src/arm9/FUN_023345d0.c --func FUN_023345d0 --addr 0x023345d0 --size 0x2c --module unk_autoload_0 --version 2.0/sp1

// Byte strchr, the narrow sibling of FUN_023346a8: searching for the
// terminator finds it, anything else past the end returns null.

#include "include/msl_string.h"

#pragma thumb on
char *FUN_023345d0(const char *s, int c)
{
    int k = (char)c;
    const char *p = s + 1;
    int v = *s;

    if (v != 0) {
        do {
            if (v == k) return (char *)(p - 1);
            v = *p++;
        } while (v != 0);
    }
    if (k != 0) return 0;
    return (char *)(p - 1);
}
