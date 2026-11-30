#include "include/msl_string.h"

void *memset(void *dst, int c, size_t n)
{
    __fill_mem((unsigned char *)dst, c, n);
    return dst;
}

