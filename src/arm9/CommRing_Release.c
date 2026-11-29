// decomp: module=unk_autoload_0 addr=0x0232b778 name=CommRing_Release
extern void (*G_023bd5ec)(int);

void CommRing_Release(int *p)
{
    if (G_023bd5ec != 0)
        G_023bd5ec(*p);
    *p = 0;
}
