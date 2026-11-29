//cpp
extern "C" {
// decomp: module=unk_autoload_0 addr=0x0232b854 name=CommRing_Clear
void CommRing_Clear(char *p)
{
    *(short *)(p + 0x8) = 0;
    *(short *)(p + 0xa) = 0;
}

}
