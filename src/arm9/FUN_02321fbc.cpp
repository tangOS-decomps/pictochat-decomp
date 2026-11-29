// decomp: module=unk_autoload_0 addr=0x02321fbc name=FUN_02321fbc
extern "C" {
    extern void FUN_02321f74(void);
    extern int TextSprite_SetText(void *, int);
    extern void *G_1fbc;
    void FUN_02321fbc(int a0, int a1, int a2) {
        FUN_02321f74();
        TextSprite_SetText(G_1fbc, a2);
    }
}
