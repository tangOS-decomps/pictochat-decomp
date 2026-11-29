//cpp
// decomp: module=unk_autoload_0 addr=0x02332e10 name=memset

#pragma thumb on
extern "C" {

void __fill_mem(unsigned char *dst, int c, unsigned int n);

void *memset(void *dst, int c, unsigned int n)
{
    __fill_mem((unsigned char *)dst, c, n);
    return dst;
}

}
