//cpp
// decomp: module=unk_autoload_0 addr=0x02320728 name=Screen_LoadObjPaletteAndSetup
extern "C" {

extern char gObjPalette_02348ee4[];
extern char gObjPaletteEnd_023490e4[];

/* GX_LoadOBJPltt shape: copies into 0x05000200 + offset. */
void GX_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
void func_0232074c(int mode);

/* Reload the main OBJ palette except its last 16 colours, then set the screens up for mode. */
void Screen_LoadObjPaletteAndSetup(int mode)
{
    int size = (int)(gObjPaletteEnd_023490e4 - gObjPalette_02348ee4) - 0x20;

    GX_LoadOBJPltt(gObjPalette_02348ee4, 0, size);
    func_0232074c(mode);
}
}
