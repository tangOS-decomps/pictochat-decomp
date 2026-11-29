// decomp: module=unk_autoload_0 addr=0x02328ce4 name=FUN_02328ce4
extern "C" {
    extern void DrawCanvas_UploadDisplay(void *p);
    extern int Keyboard_GetObjCharData(void);
    extern int Keyboard_GetObjCharDataSize(void);
    extern void FUN_02336ce8(int a, int b, int c);

    void FUN_02328ce4(void) {
        DrawCanvas_UploadDisplay((void *)0x023a0098);
        int t1 = Keyboard_GetObjCharData();
        int t2 = Keyboard_GetObjCharDataSize();
        FUN_02336ce8(t1, 0, t2);
    }
}
