// decomp: module=unk_autoload_0 addr=0x02332e10 name=memset
#include "include/msl_string.h"

void *memset(void *dst, int c, size_t n)
{
    __fill_mem((unsigned char *)dst, c, n);
    return dst;
}

