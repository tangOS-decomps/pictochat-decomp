//cpp
// decomp: module=unk_autoload_0 addr=0x0232db20 name=Font_FindCode
#pragma thumb on
#include "include/font.h"

// Binary search for code in the sorted table[lo..hi]; returns base plus the
// position found, or notFound.
extern "C" int Font_FindCode(u16 code, int lo, int hi, const u16 *table, u16 base, u16 notFound)
{
    while (lo <= hi) {
        int mid = lo + ((hi - lo) >> 1);
        if (table[mid] > code)
            hi = mid - 1;
        else if (table[mid] < code)
            lo = mid + 1;
        else
            return base + mid;
    }
    return notFound;
}
